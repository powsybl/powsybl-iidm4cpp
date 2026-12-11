/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */


#include <powsybl/iidm/extensions/iidm/NodeBreakerAreaCharacteristics.hpp>

#include <powsybl/iidm/extensions/iidm/NodeBreakerObservabilityArea.hpp>

#include <powsybl/iidm/Terminal.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>

#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

NodeBreakerAreaCharacteristics::NodeBreakerAreaCharacteristics(NodeBreakerObservabilityArea& owner, const Characteristics& characteristics, const std::set<unsigned long>& nodes) :
    AreaCharacteristics(owner, characteristics),
    m_nodes(nodes),
    m_nodeBreakerData(*this) {
}

std::vector<stdcxx::CReference<Terminal>> NodeBreakerAreaCharacteristics::getTerminals() const {
    std::vector<stdcxx::CReference<Terminal>> terminals;

    const auto& vl = m_ownerArea.getExtendable<VoltageLevel>().get();
    for(const auto& connectable : vl.getConnectables()) {
        std::vector<std::reference_wrapper<Terminal>> connectableTerminals = connectable.getTerminals();
        for(const auto& connectableTerminal : connectableTerminals) {
            if(m_nodes.count(connectableTerminal.get().getNodeBreakerView().getNode()) > 0) {
                //add this connectableTerminal, if not already in it
                auto it = std::find_if(terminals.begin(), terminals.end(), [&connectableTerminal](const stdcxx::CReference<Terminal>& ter) {
                    return stdcxx::areSame(connectableTerminal.get(), ter.get());
                });
                if (it==terminals.end()) {
                    // not already present -> add in return vector
                    terminals.emplace_back(stdcxx::cref(connectableTerminal.get()));
                }
            }
        }
    }

    return terminals;
}

const ObservabilityArea::AreaCharacteristics::NodeBreakerData& NodeBreakerAreaCharacteristics::getNodeBreakerData() const {
    return m_nodeBreakerData;
}

const ObservabilityArea::AreaCharacteristics::BusBreakerData& NodeBreakerAreaCharacteristics::getBusBreakerData() const {
    return m_busBreakerData;
}

NodeBreakerAreaCharacteristics::NodeBreakerDataImpl::NodeBreakerDataImpl(NodeBreakerAreaCharacteristics& owner) :
    m_ownerAreaCharacteristics(owner) {
}

const std::set<unsigned long>& NodeBreakerAreaCharacteristics::NodeBreakerDataImpl::getNodes() const {
    return m_ownerAreaCharacteristics.m_nodes;
}

const std::set<std::string>& NodeBreakerAreaCharacteristics::BusBreakerDataImpl::getBusIds() const {
    throw PowsyblException("Not supported in a node breaker topology");
}


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

