/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/BusBreakerObservabilityArea.hpp>

#include <powsybl/iidm/VoltageLevel.hpp>

#include <powsybl/logging/Logger.hpp>
#include <powsybl/logging/LoggerFactory.hpp>

#include <powsybl/stdcxx/reference.hpp>
#include <powsybl/stdcxx/set.hpp>

#include <boost/range/adaptor/indirected.hpp>
#include <boost/range/adaptor/map.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

BusBreakerObservabilityArea::NodeBreakerViewImpl::NodeBreakerViewImpl(BusBreakerObservabilityArea& owner) :
    NodeBreakerView(owner) {
}

std::map<unsigned long, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> BusBreakerObservabilityArea::NodeBreakerViewImpl::getObservabilityAreaByNode() const {
    throw PowsyblException("Not supported in a bus breaker topology");
}
stdcxx::CReference<ObservabilityArea::AreaCharacteristics> BusBreakerObservabilityArea::NodeBreakerViewImpl::getObservabilityArea(unsigned long /*node*/) const {
    throw PowsyblException("Not supported in a bus breaker topology");
}

BusBreakerObservabilityArea::BusBreakerViewImpl::BusBreakerViewImpl(BusBreakerObservabilityArea& owner, const std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>>& observabilityAreas) :
    BusBreakerView(owner),
    m_observabilityAreas(observabilityAreas) {
}

std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> BusBreakerObservabilityArea::BusBreakerViewImpl::getObservabilityAreaByBus(bool /*throwException*/) const {
    std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> observabilityByBus;
    for (const auto& pair : m_observabilityAreas) {
        observabilityByBus.emplace(std::make_pair(pair.first, stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*pair.second)));
    }
    return observabilityByBus;
}
stdcxx::CReference<ObservabilityArea::AreaCharacteristics> BusBreakerObservabilityArea::BusBreakerViewImpl::getObservabilityArea(const std::string& busId, bool /*throwException*/) const {
    return m_observabilityAreas.count(busId) ? stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*m_observabilityAreas.at(busId)) : stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();
}

BusBreakerObservabilityArea::BusViewImpl::BusViewImpl(BusBreakerObservabilityArea& owner) :
    BusView(owner) {
}

std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> BusBreakerObservabilityArea::BusViewImpl::getObservabilityAreaByBus(bool throwException) const {
    std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> observabilityByBus;
    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();

    for (const auto& pair : dynamic_cast<BusBreakerObservabilityArea&>(m_ownerArea).m_busBreakerView.m_observabilityAreas) {
        const auto& bus = vl.getBusView().getMergedBus(pair.first);
        if(!static_cast<bool>(bus)) {
            handleNotExistingBusError(pair.first, throwException);
        }
        std::string busViewBusId = bus.get().getId();
        
        if(observabilityByBus.count(busViewBusId)){
            const auto& previous = observabilityByBus.at(busViewBusId);
            if(!static_cast<bool>(previous) || 
               previous.get().getAreaNumber()!=pair.second->getAreaNumber() ||
               previous.get().getStatus()!=pair.second->getStatus()) {
                handleOverridingObservabilityAreaError(busViewBusId, throwException);
            }
        } else {
            observabilityByBus.emplace(std::make_pair(busViewBusId, stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*pair.second)));
        }
    }

    return observabilityByBus;
}
stdcxx::CReference<ObservabilityArea::AreaCharacteristics> BusBreakerObservabilityArea::BusViewImpl::getObservabilityArea(const std::string& busId, bool throwException) const {
    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    stdcxx::CReference<ObservabilityArea::AreaCharacteristics> areaCharacteristics;

    for (const auto& pair : dynamic_cast<BusBreakerObservabilityArea&>(m_ownerArea).m_busBreakerView.m_observabilityAreas) {
        const auto& busBreakerViewBus = vl.getBusBreakerView().getBus(pair.first);
        if(!static_cast<bool>(busBreakerViewBus)) {
            handleNotExistingBusError(pair.first, throwException);
            continue;
        }

        const auto& mergedBus = vl.getBusView().getMergedBus(pair.first);
        if(static_cast<bool>(mergedBus) && mergedBus.get().getId()==busId) {
            if(static_cast<bool>(areaCharacteristics) && (areaCharacteristics.get().getAreaNumber()!=pair.second->getAreaNumber() || areaCharacteristics.get().getStatus()!=pair.second->getStatus())) {
                handleOverridingObservabilityAreaError(busId, throwException);
            } else {
                areaCharacteristics = stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*pair.second);
            }
        }
    }

    return areaCharacteristics;
}
void BusBreakerObservabilityArea::BusViewImpl::handleNotExistingBusError(const std::string& busId, bool throwException) const {
    logging::Logger& logger = logging::LoggerFactory::getLogger<BusBreakerObservabilityArea>();
    logger.warn(stdcxx::format("Inconsistent observability areas: bus %1% does not exist anymore in bus-breaker view", busId));
    if(throwException) {
        throw PowsyblException(stdcxx::format("Inconsistent observability areas: bus %1% does not exist anymore in bus-breaker view", busId));
    }
}
void BusBreakerObservabilityArea::BusViewImpl::handleOverridingObservabilityAreaError(const std::string& busId, bool throwException) const {
    logging::Logger& logger = logging::LoggerFactory::getLogger<BusBreakerObservabilityArea>();
    logger.warn(stdcxx::format("Inconsistent observability areas: bus %1% is associated to different area numbers and/or status. Some will be lost.", busId));
    if(throwException) {
        throw PowsyblException(stdcxx::format("Inconsistent observability areas: bus %1% is associated to different area numbers and/or status", busId));
    }
}


BusBreakerObservabilityArea::BusBreakerObservabilityArea(VoltageLevel& voltageLevel, const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusView,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusBreakerView,
                                                            const std::vector<std::set<std::string>>& busBreakerViewBusesByBus) :
    ObservabilityArea(voltageLevel),
    m_nodeBreakerView(*this),
    m_busBreakerView(*this, convert(voltageLevel, observabilityAreaByBusView, observabilityAreaByBusBreakerView, busBreakerViewBusesByBus)),
    m_busView(*this) {

}


const ObservabilityArea::NodeBreakerView& BusBreakerObservabilityArea::getNodeBreakerView() const{
    return m_nodeBreakerView;
}

const ObservabilityArea::BusBreakerView& BusBreakerObservabilityArea::getBusBreakerView() const {
    return m_busBreakerView;
}

const ObservabilityArea::BusView& BusBreakerObservabilityArea::getBusView() const {
    return m_busView;
}


stdcxx::CReference<ObservabilityArea::AreaCharacteristics> BusBreakerObservabilityArea::getObservabilityArea(const Terminal& terminal) const {
    if(terminal.getBusBreakerView().getBus()) {
        return m_busBreakerView.getObservabilityArea(terminal.getBusBreakerView().getBus().get().getId());
    }
    return stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();
}

std::vector<stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> BusBreakerObservabilityArea::getObservabilityAreas() const {
    std::vector<stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> areaCharacteristics;

    auto rangeAreas = m_busBreakerView.m_observabilityAreas | boost::adaptors::map_values | boost::adaptors::indirected;
    for (const auto& area : rangeAreas) {
        auto it = std::find_if(areaCharacteristics.begin(), areaCharacteristics.end(), [&area](const stdcxx::CReference<ObservabilityArea::AreaCharacteristics>& areaRef){
            return stdcxx::areSame(area, areaRef.get()); 
        });
        if(it==areaCharacteristics.end()){
            areaCharacteristics.emplace_back(stdcxx::cref<ObservabilityArea::AreaCharacteristics>(area));
        }
    }

    return areaCharacteristics;
}

bool BusBreakerObservabilityArea::isConsistentWithTopology() const {
    const auto& vl = getExtendable<VoltageLevel>().get();

    std::vector<std::set<std::string>> trueBuses;
    for (const auto& bus : vl.getBusView().getBuses()) {
        auto busesIds = vl.getBusBreakerView().getBusesIdsFromBusViewBusId(bus.getId());
        if(!busesIds.empty()) {
            trueBuses.emplace_back(busesIds);
        }
    }

    for (const auto& areaCharacteristics : getObservabilityAreas()) {
        const auto& definedBuses = areaCharacteristics.get().getBusBreakerData().getBusIds();

        bool isDefinedSetContainedInTrue = false;
        for (const auto& trueBusesIds : trueBuses) {
            if(stdcxx::containsSubSet<std::string>(trueBusesIds, definedBuses)) {
                isDefinedSetContainedInTrue = true;
                break;
            }
        }
        if(!isDefinedSetContainedInTrue) {
            return false;
        }
    }

    for (const auto& trueBusesIds : trueBuses) {
        bool isTrueContainedInDefined = false;

        for (const auto& areaCharacteristics : getObservabilityAreas()) {
            if(stdcxx::containsSubSet<std::string>(areaCharacteristics.get().getBusBreakerData().getBusIds(), trueBusesIds)) {
                isTrueContainedInDefined = true;
                break;
            }
        }
        if(!isTrueContainedInDefined) {
            return false;
        }
    }

    return true;
}

std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>> BusBreakerObservabilityArea::convert(VoltageLevel& voltageLevel, const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusView,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusBreakerView,
                                                            const std::vector<std::set<std::string>>& busBreakerViewBusesByBus) {
    std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>> observabilityAreas;

    if(observabilityAreaByBusBreakerView.empty()) {
        //Areas defined by bus-view buses, retrieve bus breaker bus ids from voltage level topology
        for (const auto& pair : observabilityAreaByBusView) {
            std::string busViewBusId = pair.first;
            const auto& bus = voltageLevel.getBusView().getBus(busViewBusId);
            if(!static_cast<bool>(bus)) {
                throw PowsyblException(stdcxx::format("Bus-view bus %1% does not exist", busViewBusId));
            }
            std::set<std::string> busBreakerBusesIds = voltageLevel.getBusBreakerView().getBusesIdsFromBusViewBusId(busViewBusId);
            std::shared_ptr<BusBreakerAreaCharacteristics> bbkAreaChar = std::make_shared<BusBreakerAreaCharacteristics>(*this, pair.second, busBreakerBusesIds);
            for (const auto& bus : busBreakerBusesIds) {
                observabilityAreas[bus] = bbkAreaChar;
            }
        }
    } else {
        //Areas defined by busbreaker-view buses
        for (const auto& buses : busBreakerViewBusesByBus) {
            std::shared_ptr<BusBreakerAreaCharacteristics> bbkAreaChar = std::make_shared<BusBreakerAreaCharacteristics>(*this, observabilityAreaByBusBreakerView.at(*buses.begin()), buses);
            for (const auto& bus : buses) {
                observabilityAreas[bus] = bbkAreaChar;
            }
        }
    }

    return observabilityAreas;
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
