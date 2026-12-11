/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */


#include <powsybl/iidm/extensions/iidm/BusBreakerAreaCharacteristics.hpp>

#include <powsybl/iidm/extensions/iidm/BusBreakerObservabilityArea.hpp>

#include <powsybl/iidm/Terminal.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>

#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

BusBreakerAreaCharacteristics::BusBreakerAreaCharacteristics(BusBreakerObservabilityArea& owner, const Characteristics& characteristics, const std::set<std::string>& buses) :
    AreaCharacteristics(owner, characteristics),
    m_buses(buses),
    m_busBreakerData(*this) {
}

std::vector<stdcxx::CReference<Terminal>> BusBreakerAreaCharacteristics::getTerminals() const {
    std::vector<stdcxx::CReference<Terminal>> terminals;

    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    for(const auto& connectable : vl.getConnectables()) {
        std::vector<std::reference_wrapper<Terminal>> connectableTerminals = connectable.getTerminals();
        for(const auto& connectableTerminal : connectableTerminals) {
            const auto& bus = connectableTerminal.get().getBusBreakerView().getBus();

            if(static_cast<bool>(bus) && m_buses.count(bus.get().getId())) {
                terminals.emplace_back(stdcxx::cref(connectableTerminal.get()));
            }
        }
    }

    return terminals;
}

const ObservabilityArea::AreaCharacteristics::NodeBreakerData& BusBreakerAreaCharacteristics::getNodeBreakerData() const {
    return m_nodeBreakerData;
}

const ObservabilityArea::AreaCharacteristics::BusBreakerData& BusBreakerAreaCharacteristics::getBusBreakerData() const {
    return m_busBreakerData;
}

BusBreakerAreaCharacteristics::BusBreakerDataImpl::BusBreakerDataImpl(BusBreakerAreaCharacteristics& owner) :
    m_ownerAreaCharacteristics(owner) {
}

const std::set<unsigned long>& BusBreakerAreaCharacteristics::NodeBreakerDataImpl::getNodes() const {
    throw PowsyblException("Not supported in a bus breaker topology");
}

const std::set<std::string>& BusBreakerAreaCharacteristics::BusBreakerDataImpl::getBusIds() const {
    return m_ownerAreaCharacteristics.m_buses;
}


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

