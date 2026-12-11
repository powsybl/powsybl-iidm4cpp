/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/NodeBreakerObservabilityArea.hpp>

#include <powsybl/iidm/VoltageLevel.hpp>
#include <powsybl/iidm/util/Networks.hpp>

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

NodeBreakerObservabilityArea::NodeBreakerViewImpl::NodeBreakerViewImpl(NodeBreakerObservabilityArea& owner, const std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>>& observabilityAreas) :
    NodeBreakerView(owner),
    m_observabilityAreas(observabilityAreas) {
}

std::map<unsigned long, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> NodeBreakerObservabilityArea::NodeBreakerViewImpl::getObservabilityAreaByNode() const {
    std::map<unsigned long, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> observabilityByNode;
    for (const auto& pair : m_observabilityAreas) {
        observabilityByNode.emplace(std::make_pair(pair.first, stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*pair.second)));
    }
    return observabilityByNode;
}

stdcxx::CReference<ObservabilityArea::AreaCharacteristics> NodeBreakerObservabilityArea::NodeBreakerViewImpl::getObservabilityArea(unsigned long node) const {
    return m_observabilityAreas.count(node) ? stdcxx::cref<ObservabilityArea::AreaCharacteristics>(*m_observabilityAreas.at(node)) : stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();
}

NodeBreakerObservabilityArea::BusBreakerViewImpl::BusBreakerViewImpl(NodeBreakerObservabilityArea& owner) :
    BusBreakerView(owner) {
}

std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> NodeBreakerObservabilityArea::BusBreakerViewImpl::getObservabilityAreaByBus(bool throwException) const {
    std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> observabilityByBus;

    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    auto vlNodesByBus = Networks::getNodesByBus(vl);

    for(const auto& pairNodesByBus : vlNodesByBus) {
        const auto& areaCharacteristics = dynamic_cast<NodeBreakerObservabilityArea&>(m_ownerArea).getObservabilityArea(pairNodesByBus.first, pairNodesByBus.second, throwException);

        for(const auto& busId : vl.getBusBreakerView().getBusesIdsFromBusViewBusId(pairNodesByBus.first)) {
            observabilityByBus.emplace(std::make_pair(busId, areaCharacteristics));
        }
    }

    return observabilityByBus;
}

stdcxx::CReference<ObservabilityArea::AreaCharacteristics> NodeBreakerObservabilityArea::BusBreakerViewImpl::getObservabilityArea(const std::string& busId, bool throwException) const {
    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    stdcxx::CReference<Bus> bus = vl.getBusBreakerView().getBus(busId);
    if(!static_cast<bool>(bus)) {
        //no bus-breaker bus with the given id
        return stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();
    }

    for (const auto& terminal : bus.get().getConnectedTerminals()) {
        const auto& busViewBus = terminal.getBusView().getBus();
        if(static_cast<bool>(busViewBus)) {
            //use the first bus-view bus found
            std::string busViewBusId = busViewBus.get().getId();
            return dynamic_cast<NodeBreakerObservabilityArea&>(m_ownerArea).getObservabilityArea(busViewBusId, Networks::getNodesByBus(vl).at(busViewBusId), throwException);
        }
    }
    //no suitable bus-view bus found connected to the given bus-breaker bus id
    return stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();
}

NodeBreakerObservabilityArea::BusViewImpl::BusViewImpl(NodeBreakerObservabilityArea& owner) :
    BusView(owner) {
}

std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> NodeBreakerObservabilityArea::BusViewImpl::getObservabilityAreaByBus(bool throwException) const {
    std::map<std::string, stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> observabilityByBus;

    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    auto vlNodesByBus = Networks::getNodesByBus(vl);
    for(const auto& pairNodesByBus : vlNodesByBus) {
        const auto& areaCharacteristics = dynamic_cast<NodeBreakerObservabilityArea&>(m_ownerArea).getObservabilityArea(pairNodesByBus.first, pairNodesByBus.second, throwException);
        observabilityByBus.emplace(std::make_pair(pairNodesByBus.first, areaCharacteristics));
    }

    return observabilityByBus;
}

stdcxx::CReference<ObservabilityArea::AreaCharacteristics> NodeBreakerObservabilityArea::BusViewImpl::getObservabilityArea(const std::string& busId, bool throwException) const {
    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    return dynamic_cast<NodeBreakerObservabilityArea&>(m_ownerArea).getObservabilityArea(busId, Networks::getNodesByBus(vl).at(busId), throwException);
}

NodeBreakerObservabilityArea::NodeBreakerObservabilityArea(VoltageLevel& voltageLevel, const std::map<unsigned long, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByNode,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBus,
                                                            const std::vector<std::set<unsigned long>>& nodesByBus) :
    ObservabilityArea(voltageLevel),
    m_nodeBreakerView(*this, convert(voltageLevel, observabilityAreaByNode, observabilityAreaByBus, nodesByBus)),
    m_busBreakerView(*this),
    m_busView(*this) {

}


const ObservabilityArea::NodeBreakerView& NodeBreakerObservabilityArea::getNodeBreakerView() const{
    return m_nodeBreakerView;
}

const ObservabilityArea::BusBreakerView& NodeBreakerObservabilityArea::getBusBreakerView() const {
    return m_busBreakerView;
}

const ObservabilityArea::BusView& NodeBreakerObservabilityArea::getBusView() const {
    return m_busView;
}


stdcxx::CReference<ObservabilityArea::AreaCharacteristics> NodeBreakerObservabilityArea::getObservabilityArea(const Terminal& terminal) const {
    return m_nodeBreakerView.getObservabilityArea(terminal.getNodeBreakerView().getNode());
}

std::vector<stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> NodeBreakerObservabilityArea::getObservabilityAreas() const {
    std::vector<stdcxx::CReference<ObservabilityArea::AreaCharacteristics>> areaCharacteristics;

    auto rangeAreas = m_nodeBreakerView.m_observabilityAreas | boost::adaptors::map_values | boost::adaptors::indirected;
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



bool NodeBreakerObservabilityArea::isConsistentWithTopology() const {
    const auto& vl = getExtendable<VoltageLevel>().get();
    auto vlNodesByBus = Networks::getNodesByBus(vl);

    for (const auto& areaCharacteristics : getObservabilityAreas()) {
        const auto& definedNodeSet = areaCharacteristics.get().getNodeBreakerData().getNodes();

        bool isDefinedSetContainedInTrue = false;
        for (const auto& pair : vlNodesByBus) {
            if(stdcxx::containsSubSet<unsigned long>(pair.second, definedNodeSet)) {
                isDefinedSetContainedInTrue = true;
                break;
            }
        }
        if(!isDefinedSetContainedInTrue) {
            return false;
        }
    }

    for (const auto& pair : vlNodesByBus) {
        bool isTrueContainedInDefined = false;
        for (const auto& areaCharacteristics : getObservabilityAreas()) {
            if(stdcxx::containsSubSet<unsigned long>(areaCharacteristics.get().getNodeBreakerData().getNodes(), pair.second)) {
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


std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>> NodeBreakerObservabilityArea::convert(VoltageLevel& voltageLevel, const std::map<unsigned long, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByNode,
                                                                    const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBus,
                                                                    const std::vector<std::set<unsigned long>>& nodesByBus) {

    std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>> observabilityAreas;

    if(observabilityAreaByNode.empty()) {
        //defined by bus :
        auto vlNodesByBus = Networks::getNodesByBus(voltageLevel);
        for (const auto& pair : observabilityAreaByBus) {
            std::string busViewBusId = pair.first;
            const auto& bus = voltageLevel.getBusView().getBus(busViewBusId);
            if(!static_cast<bool>(bus)) {
                throw PowsyblException(stdcxx::format("Bus-view bus %1% does not exist", busViewBusId));
            }
            std::shared_ptr<NodeBreakerAreaCharacteristics> nbkAreaChar = std::make_shared<NodeBreakerAreaCharacteristics>(*this, pair.second, vlNodesByBus.at(busViewBusId));
            for (const auto& node: vlNodesByBus.at(busViewBusId)) {
                observabilityAreas[node] = nbkAreaChar;
            }
        }

    } else {
        //defined by nodes :
        for (const auto& nodes : nodesByBus) {
            std::shared_ptr<NodeBreakerAreaCharacteristics> nbkAreaChar = std::make_shared<NodeBreakerAreaCharacteristics>(*this, observabilityAreaByNode.at(*nodes.begin()), nodes);
            for (const auto& node : nodes) {
                observabilityAreas[node] = nbkAreaChar;
            }
        }
    }
    return observabilityAreas;
}

stdcxx::CReference<ObservabilityArea::AreaCharacteristics> NodeBreakerObservabilityArea::getObservabilityArea(const std::string& busId, const std::set<unsigned long>& nodes, bool throwException) {
    stdcxx::CReference<ObservabilityArea::AreaCharacteristics> value = stdcxx::CReference<ObservabilityArea::AreaCharacteristics>();

    for (const auto& node : nodes) {
        stdcxx::CReference<ObservabilityArea::AreaCharacteristics> tmp = m_nodeBreakerView.getObservabilityArea(node);
        if(!static_cast<bool>(value)) {
            value = tmp;
        } else {
            if(!static_cast<bool>(tmp)) {
                handleIncompleteObservabilityAreaError(busId, throwException);
                continue;
            }
            if(tmp.get().getAreaNumber()!=value.get().getAreaNumber() ||
               tmp.get().getStatus()!=value.get().getStatus()) {
                handleOverridingObservabilityArea(busId, throwException);
            }
        }
    }
    return value;
}

void NodeBreakerObservabilityArea::handleIncompleteObservabilityAreaError(const std::string& busId, bool throwException) {
    logging::Logger& logger = logging::LoggerFactory::getLogger<NodeBreakerObservabilityArea>();
    logger.warn(stdcxx::format("Inconsistent observability areas: only part of nodes of bus-view bus %1% are defined", busId));
    if(throwException) {
        throw PowsyblException(stdcxx::format("Inconsistent observability areas: only part of nodes of bus-view bus %1% are defined", busId));
    }
}

void NodeBreakerObservabilityArea::handleOverridingObservabilityArea(const std::string& busId, bool throwException) {
    logging::Logger& logger = logging::LoggerFactory::getLogger<NodeBreakerObservabilityArea>();
    logger.warn(stdcxx::format("Inconsistent observability areas: bus-view bus %1% has different area numbers and/or status. Some will be lost.", busId));
    if(throwException) {
        throw PowsyblException(stdcxx::format("Inconsistent observability areas: bus-view bus %1% has different area numbers and/or status", busId));
    }
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
