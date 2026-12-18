/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/util/LimitViolationUtils.hpp>

#include <powsybl/AssertionError.hpp>
#include <powsybl/iidm/CurrentLimits.hpp>
#include <powsybl/iidm/Enum.hpp>
#include <powsybl/stdcxx/format.hpp>
#include <powsybl/stdcxx/make_unique.hpp>
#include <powsybl/stdcxx/math.hpp>
#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

namespace LimitViolationUtils {

PermanentLimitCheckResult checkPermanentLimitIfAny(const LoadingLimits& limits, double limitReduction, double i) {
    return {!std::isnan(limits.getPermanentLimit()) && !std::isnan(i) && std::isgreaterequal(i, limits.getPermanentLimit() * limitReduction),
            limits.getPermanentLimit(),
            limits.getPermanentLimitName(),
            limitReduction,
            limits.getLimitsGroupId()};
}

bool checkPermanentLimit(const Branch& branch, const TwoSides& side, double limitReduction, double i, const LimitType& type) {
    stdcxx::const_range<LoadingLimits> allSelectedLimits = branch.getAllSelectedLoadingLimits(type, side);
    for (const auto& limits : allSelectedLimits) {
        if(limits.getDetectionKind()==DetectionKind::HIGH && checkPermanentLimitIfAny(limits, limitReduction, i).m_isOverloaded) {
            return true;
        }
    }
    return false;
}
bool checkPermanentLimit(const ThreeWindingsTransformer& transformer, const ThreeSides& side, double limitReduction, double i, const LimitType& type) {
    stdcxx::const_range<LoadingLimits> allSelectedLimits = transformer.getLeg(side).getAllSelectedLoadingLimits(type);
    for (const auto& limits : allSelectedLimits) {
        if(limits.getDetectionKind()==DetectionKind::HIGH && checkPermanentLimitIfAny(limits, limitReduction, i).m_isOverloaded) {
            return true;
        }
    }
    return false;
}

std::unique_ptr<Overload> getOverloadHigh(const LoadingLimits& limits, double limitReduction, double i) {
    std::unique_ptr<Overload> res;

    if (!std::isnan(limits.getPermanentLimit()) && !std::isnan(i)) {
        std::string previousLimitName = limits.getPermanentLimitName();
        const std::string& limitsGroupId = limits.getLimitsGroupId();
        double previousLimit = limits.getPermanentLimit();
        bool bcheckLastTemporaryLimit = false; 
        for (const auto& tl : limits.getTemporaryLimits()) { // iterate in ascending order
            if (std::isgreaterequal(i, previousLimit * limitReduction) && std::isless(i, tl.getValue() * limitReduction)) {
                res = stdcxx::make_unique<Overload>(tl, limitsGroupId, previousLimitName, previousLimit, limitReduction);
                return res;
            }
            
            previousLimitName = tl.getName();
            previousLimit = tl.getValue();
            bcheckLastTemporaryLimit = true;
        }
        if(bcheckLastTemporaryLimit && std::isgreaterequal(i, previousLimit * limitReduction)) {
            res = stdcxx::make_unique<Overload>(limitsGroupId, previousLimitName, previousLimit, limitReduction);
        }
    }

    return res;
}

std::unique_ptr<Overload> getOverloadLow(const LoadingLimits& limits, double limitReduction, double i) {
    std::unique_ptr<Overload> res;

    stdcxx::CReference<LoadingLimits::TemporaryLimit> previousTemporaryLimit;
    for(const auto& tl : limits.getTemporaryLimits()) {
        if(std::isgreaterequal(i, tl.getValue() * limitReduction)) {
            previousTemporaryLimit = stdcxx::cref(tl);
        } else {
            break;
        }
    }
    if(static_cast<bool>(previousTemporaryLimit)) {
        res = stdcxx::make_unique<Overload>(previousTemporaryLimit.get(), limits.getLimitsGroupId(), previousTemporaryLimit.get().getName(), previousTemporaryLimit.get().getValue(), limitReduction);
    }
    return res;
}


std::unique_ptr<Overload> getOverload(const LoadingLimits& limits, double limitReduction, double i) {
    switch(limits.getDetectionKind()) {
        case DetectionKind::HIGH: {
            return getOverloadHigh(limits, limitReduction, i);
        }
        case DetectionKind::LOW: {
            return getOverloadLow(limits, limitReduction, i);
        }
        default:
            throw AssertionError(stdcxx::format("Unexpected detectionKind value: %1%", limits.getDetectionKind()));
    }
}

std::unique_ptr<Overload> checkTemporaryLimits(const Branch& branch, const TwoSides& side, double limitReduction, double i, const LimitType& type) {
    stdcxx::CReference<LoadingLimits> limits = branch.getLimits(type, side);
    if(static_cast<bool>(limits)) {
        return getOverload(limits.get(), limitReduction, i);
    }
    return std::unique_ptr<Overload>();
}
std::unique_ptr<Overload> checkTemporaryLimits(const ThreeWindingsTransformer& transformer, const ThreeSides& side, double limitReduction, double i, const LimitType& type) {
    stdcxx::CReference<LoadingLimits> limits = transformer.getLeg(side).getLimits(type);
    if(static_cast<bool>(limits)) {
        return getOverload(limits.get(), limitReduction, i);
    }
    return std::unique_ptr<Overload>();
}
std::vector<std::unique_ptr<Overload>> checkAllTemporaryLimits(const Branch& branch, const TwoSides& side, double limitReduction, double i, const LimitType& type) {
    return checkAllTemporaryLimits(branch, side, limitReduction, {}, i, type);
}
std::vector<std::unique_ptr<Overload>> checkAllTemporaryLimits(const Branch& branch, const TwoSides& side, double limitReduction, const std::list<std::string>& reducedGroupIds, double i, const LimitType& type) {
    std::vector<std::unique_ptr<Overload>> overloads;
    stdcxx::const_range<LoadingLimits> allSelectedLimits = branch.getAllSelectedLoadingLimits(type, side);

    for (const auto& limits : allSelectedLimits) {
        double reductionValue = 1;
        if(reducedGroupIds.empty() || std::find(reducedGroupIds.cbegin(), reducedGroupIds.cend(), limits.getLimitsGroupId())!=reducedGroupIds.cend()){
            reductionValue = limitReduction;
        }

        std::unique_ptr<Overload> overload = getOverload(limits, reductionValue, i);
        if(static_cast<bool>(overload)) {
            overloads.emplace_back(std::move(overload));
        }
    }
    return overloads;
}

std::vector<std::unique_ptr<Overload>> checkAllTemporaryLimits(const ThreeWindingsTransformer& transformer, const ThreeSides& side, double limitReduction, double i, const LimitType& type) {
    return checkAllTemporaryLimits(transformer, side, limitReduction, {}, i, type);
}
std::vector<std::unique_ptr<Overload>> checkAllTemporaryLimits(const ThreeWindingsTransformer& transformer, const ThreeSides& side, double limitReduction, const std::list<std::string>& reducedGroupIds, double i, const LimitType& type) {
    std::vector<std::unique_ptr<Overload>> overloads;
    stdcxx::const_range<LoadingLimits> allSelectedLimits = transformer.getLeg(side).getAllSelectedLoadingLimits(type);

    for (const auto& limits : allSelectedLimits) {
        double reductionValue = 1;
        if(reducedGroupIds.empty() || std::find(reducedGroupIds.cbegin(), reducedGroupIds.cend(), limits.getLimitsGroupId())!=reducedGroupIds.cend()){
            reductionValue = limitReduction;
        }

        std::unique_ptr<Overload> overload = getOverload(limits, reductionValue, i);
        if(static_cast<bool>(overload)) {
            overloads.emplace_back(std::move(overload));
        }
    }
    return overloads;
}

double getValueForLimit(const Terminal& terminal, const LimitType& type) {
    switch (type) {
        case LimitType::ACTIVE_POWER:
            return terminal.getP();

        case LimitType::APPARENT_POWER:
            return std::sqrt(terminal.getP() * terminal.getP() + terminal.getQ() * terminal.getQ());

        case LimitType::CURRENT:
            return terminal.getI();

        case LimitType::VOLTAGE:
        case LimitType::VOLTAGE_ANGLE:
        default:
            throw AssertionError(stdcxx::format("Getting %1% limits is not supported", type));
    }
}

}  // namespace LimitViolationUtils

}  // namespace iidm

}  // namespace powsybl
