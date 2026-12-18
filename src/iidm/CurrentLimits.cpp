/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/CurrentLimits.hpp>

#include <powsybl/iidm/ValidationUtils.hpp>

namespace powsybl {

namespace iidm {

CurrentLimits::CurrentLimits(OperationalLimitsGroup& owner, double permanentLimit, const std::string& permanentLimitName, const TemporaryLimits& temporaryLimits, const FictitiousLimits& fictitiousLimits) :
    LoadingLimits(owner, permanentLimit, permanentLimitName, temporaryLimits, fictitiousLimits) {
}
CurrentLimits::CurrentLimits(OperationalLimitsGroup& owner, double permanentLimit, const TemporaryLimits& temporaryLimits, const FictitiousLimits& fictitiousLimits) :
    LoadingLimits(owner, permanentLimit, temporaryLimits, fictitiousLimits) {
}
CurrentLimits::CurrentLimits(OperationalLimitsGroup& owner, const TemporaryLimits& temporaryLimits, const FictitiousLimits& fictitiousLimits) :
    LoadingLimits(owner, temporaryLimits, fictitiousLimits) {
}

const LimitType& CurrentLimits::getLimitType() const {
    static LimitType s_type = LimitType::CURRENT;
    return s_type;
}

void CurrentLimits::remove() {
    m_limitsGroup.get().removeCurrentLimits();
}

}  // namespace iidm

}  // namespace powsybl
