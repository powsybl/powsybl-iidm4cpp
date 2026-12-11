/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/ObservabilityAreaAdder.hpp>

#include <powsybl/iidm/VoltageLevel.hpp>

#include <powsybl/iidm/extensions/iidm/BusBreakerObservabilityArea.hpp>
#include <powsybl/iidm/extensions/iidm/NodeBreakerObservabilityArea.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

ObservabilityAreaAdder::ObservabilityAreaAdder(Extendable& extendable) :
    ExtensionAdder(extendable) {
}

std::unique_ptr<Extension> ObservabilityAreaAdder::createExtension(Extendable& extendable) const {

    unsigned long nonEmptyMap = (m_observabilityAreaByNodes.empty() ? 0 : 1) +
                                (m_observabilityAreaByBusBreakerViewBus.empty() ? 0 : 1) +
                                (m_observabilityAreaByBusViewBus.empty() ? 0 : 1);
    if(nonEmptyMap > 1) {
        throw PowsyblException("Observability areas must be exclusively filled by bus-view buses OR nodes, not both");
    }

    // assert the Extendable is a VoltageLevel
    if (!stdcxx::isInstanceOf<VoltageLevel>(extendable)) {
        throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<VoltageLevel>()));
    }
    auto& voltageLevel = dynamic_cast<VoltageLevel&>(extendable);

    if(voltageLevel.getTopologyKind() == TopologyKind::NODE_BREAKER) {
        if(!m_observabilityAreaByBusBreakerViewBus.empty()) {
            throw PowsyblException("Observability areas must be exclusively filled by bus-view buses or nodes in node-breaker voltage levels");
        }
        return std::unique_ptr<NodeBreakerObservabilityArea>(new NodeBreakerObservabilityArea(voltageLevel, m_observabilityAreaByNodes, m_observabilityAreaByBusViewBus, m_nodesByBus));
    } else if(voltageLevel.getTopologyKind() == TopologyKind::BUS_BREAKER) {
        if (!m_observabilityAreaByNodes.empty()) {
            throw PowsyblException("Observability areas must be exclusively filled by bus-view buses or bus-breaker-view buses in bus-breaker voltage levels");
        }
        return std::unique_ptr<BusBreakerObservabilityArea>(new BusBreakerObservabilityArea(voltageLevel, m_observabilityAreaByBusViewBus, m_observabilityAreaByBusBreakerViewBus, m_busBreakerViewBusesByBusViewBus));
    }
    throw AssertionError(stdcxx::format("Unexpected voltage level %1% topology: %2%", voltageLevel.getId(), voltageLevel.getTopologyKind()));
}



ObservabilityAreaAdder& ObservabilityAreaAdder::withObservabilityAreaByBusViewBus(const std::string& busViewBusId, unsigned long observabilityAreaNumber, 
                                                                const ObservabilityArea::ObservabilityStatus& status) {

    m_observabilityAreaByBusViewBus[busViewBusId] = ObservabilityArea::AreaCharacteristics::Characteristics{observabilityAreaNumber, status};
    return *this;
}

ObservabilityAreaAdder& ObservabilityAreaAdder::withObservabilityAreaByBusBreakerViewBuses(const std::set<std::string>& busBreakerViewBusIds, unsigned long observabilityAreaNumber, 
                                                                        const ObservabilityArea::ObservabilityStatus& status) {
    for (const auto& busId : busBreakerViewBusIds) {
        m_observabilityAreaByBusBreakerViewBus[busId] = ObservabilityArea::AreaCharacteristics::Characteristics{observabilityAreaNumber, status};
    }
    m_busBreakerViewBusesByBusViewBus.emplace_back(busBreakerViewBusIds);
    return *this;
}

ObservabilityAreaAdder& ObservabilityAreaAdder::withObservabilityAreaByNodes(const std::set<unsigned long>& nodes, unsigned long observabilityAreaNumber, 
                                                                        const ObservabilityArea::ObservabilityStatus& status) {
    for (const auto& node : nodes) {
        m_observabilityAreaByNodes[node] = ObservabilityArea::AreaCharacteristics::Characteristics{observabilityAreaNumber, status};
    }
    m_nodesByBus.emplace_back(nodes);
    return *this;
}



}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
