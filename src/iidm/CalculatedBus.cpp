/**
 * Copyright (c) 2018, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include "CalculatedBus.hpp"

#include <powsybl/iidm/ConnectedComponentsManager.hpp>
#include <powsybl/iidm/Switch.hpp>
#include <powsybl/iidm/SynchronousComponentsManager.hpp>
#include <powsybl/iidm/TopologyVisitor.hpp>
#include <powsybl/iidm/VoltageLevel.hpp>
#include <powsybl/iidm/util/Networks.hpp>
#include <powsybl/stdcxx/cast.hpp>
#include <powsybl/stdcxx/math.hpp>

#include "NodeTerminal.hpp"

namespace powsybl {

namespace iidm {

CalculatedBus::CalculatedBus(const std::string& id, const std::string& name, bool fictitious, VoltageLevel& voltageLevel, const std::vector<unsigned long>& nodes, std::vector<std::reference_wrapper<NodeTerminal> >&& terminals) :
    Bus(id, name, fictitious),
    m_voltageLevel(voltageLevel),
    m_connectedTerminals(std::move(terminals)),
    m_terminalRef(findTerminal(voltageLevel, nodes, m_connectedTerminals)),
    m_nodes(nodes.begin(), nodes.end()) {
        m_connectableTerminals.clear();
        //only "connected" NodeTerminals are passed to this constructor
}

void CalculatedBus::checkValidity() const {
    if (!m_valid) {
        throw PowsyblException("Bus has been invalidated");
    }
}

stdcxx::CReference<NodeTerminal> CalculatedBus::findTerminal(const VoltageLevel& voltageLevel, const std::vector<unsigned long>& nodes, const std::vector<std::reference_wrapper<NodeTerminal> >& terminals) {
    if (!terminals.empty()) {
        return stdcxx::cref<NodeTerminal>(terminals.front().get());
    }
    return stdcxx::cref<NodeTerminal>(Networks::getEquivalentTerminal(voltageLevel, nodes.front()));
}

double CalculatedBus::getAngle() const {
    checkValidity();

    return static_cast<bool>(m_terminalRef) ? m_terminalRef.get().getAngle() : stdcxx::nan();
}

stdcxx::CReference<Component> CalculatedBus::getConnectedComponent() const {
    checkValidity();
    ConnectedComponentsManager& ccm = m_voltageLevel.get().getNetwork().getConnectedComponentsManager();
    ccm.update();
    return m_terminalRef ? stdcxx::cref(ccm.getComponent(m_terminalRef.get().getConnectedComponentNumber())) : stdcxx::cref<Component>();
}

stdcxx::Reference<Component> CalculatedBus::getConnectedComponent() {
    return stdcxx::ref(static_cast<const CalculatedBus*>(this)->getConnectedComponent());
}

unsigned long CalculatedBus::getConnectedTerminalCount() const {
    checkValidity();

    return m_connectedTerminals.size();
}

stdcxx::const_range<Terminal> CalculatedBus::getConnectedTerminals() const {
    checkValidity();

    const auto& mapper = stdcxx::map<std::reference_wrapper<NodeTerminal>, Terminal>;

    return m_connectedTerminals | boost::adaptors::transformed(mapper);
}

stdcxx::range<Terminal> CalculatedBus::getConnectedTerminals() {
    checkValidity();

    const auto& mapper = stdcxx::map<std::reference_wrapper<NodeTerminal>, Terminal>;

    return m_connectedTerminals | boost::adaptors::transformed(mapper);
}

stdcxx::range<Terminal> CalculatedBus::getConnectableTerminals() {
    checkValidity();
    if(m_connectableTerminals.empty()) {
        buildConnectableTerminalsCache();
    }
    const auto& mapper = stdcxx::map<std::reference_wrapper<NodeTerminal>, Terminal>;

    return m_connectableTerminals | boost::adaptors::transformed(mapper);
}

stdcxx::CReference<Component> CalculatedBus::getSynchronousComponent() const {
    checkValidity();
    SynchronousComponentsManager& scm = m_voltageLevel.get().getNetwork().getSynchronousComponentsManager();
    scm.update();
    return m_terminalRef ? stdcxx::cref(scm.getComponent(m_terminalRef.get().getSynchronousComponentNumber())) : stdcxx::cref<Component>();
}

stdcxx::Reference<Component> CalculatedBus::getSynchronousComponent() {
    return stdcxx::ref(static_cast<const CalculatedBus*>(this)->getSynchronousComponent());
}

double CalculatedBus::getV() const {
    checkValidity();

    return static_cast<bool>(m_terminalRef) ? m_terminalRef.get().getV() : stdcxx::nan();
}

const VoltageLevel& CalculatedBus::getVoltageLevel() const {
    return m_voltageLevel;
}

VoltageLevel& CalculatedBus::getVoltageLevel() {
    return m_voltageLevel;
}

void CalculatedBus::invalidate() {
    m_valid = false;
    m_voltageLevel.reset();
    m_connectedTerminals.clear();
    m_connectableTerminals.clear();
    m_terminalRef.reset();
}

Bus& CalculatedBus::setAngle(double angle) {
    checkValidity();
    for (auto& terminal : m_connectedTerminals) {
        terminal.get().setAngle(angle);
    }

    return *this;
}

void CalculatedBus::setConnectedComponentNumber(const stdcxx::optional<unsigned long>& connectedComponentNumber) {
    checkValidity();
    for (auto terminal : m_connectedTerminals) {
        terminal.get().setConnectedComponentNumber(connectedComponentNumber);
    }
}

void CalculatedBus::setSynchronousComponentNumber(const stdcxx::optional<unsigned long>& synchronousComponentNumber) {
    checkValidity();
    for (auto terminal : m_connectedTerminals) {
        terminal.get().setSynchronousComponentNumber(synchronousComponentNumber);
    }
}

Bus& CalculatedBus::setV(double v) {
    checkValidity();
    for (auto& terminal : m_connectedTerminals) {
        terminal.get().setV(v);
    }

    return *this;
}

void CalculatedBus::visitConnectedOrConnectableEquipments(TopologyVisitor& visitor) {
    TopologyVisitor::visitEquipments(getConnectableTerminals(), visitor);
}

double CalculatedBus::getFictitiousP0() const {
    checkValidity();

    if(!m_voltageLevel.get().getNodeBreakerView().hasFictitiousP0()) {
        return stdcxx::nan();
    }

    double fictP0 = 0.0;
    bool hasValue = false;
    for (const auto& node : m_nodes) {
        double nfictP0 = m_voltageLevel.get().getNodeBreakerView().getFictitiousP0(node);
        if(!std::isnan(nfictP0)) {
            fictP0 += nfictP0;
            hasValue = true;
        }
    }
    if(hasValue) {
        return fictP0;
    }
    return stdcxx::nan();
}

double CalculatedBus::getFictitiousQ0() const {
    checkValidity();

    if(!m_voltageLevel.get().getNodeBreakerView().hasFictitiousQ0()) {
        return stdcxx::nan();
    }

    double fictQ0 = 0.0;
    bool hasValue = false;
    for (const auto& node : m_nodes) {
        double nFictQ0 = m_voltageLevel.get().getNodeBreakerView().getFictitiousQ0(node);
        if(!std::isnan(nFictQ0)) {
            fictQ0 += nFictQ0;
            hasValue = true;
        }
    }
    if(hasValue) {
        return fictQ0;
    }
    return stdcxx::nan();
}

Bus& CalculatedBus::setFictitiousP0(double p0) {
    checkValidity();

    for (const auto& node : m_nodes) {
        m_voltageLevel.get().getNodeBreakerView().setFictitiousP0(node, 0.0);
    }

    if(!m_nodes.empty()){
        m_voltageLevel.get().getNodeBreakerView().setFictitiousP0(*m_nodes.begin(),p0);
    } else {
        throw PowsyblException(stdcxx::format("Bus %1% should contain at least one node", getId()));
    }

    return *this;
}

Bus& CalculatedBus::setFictitiousQ0(double q0) {
    checkValidity();

    for (const auto& node : m_nodes) {
        m_voltageLevel.get().getNodeBreakerView().setFictitiousQ0(node, 0.0);
    }

    if(!m_nodes.empty()){
        m_voltageLevel.get().getNodeBreakerView().setFictitiousQ0(*m_nodes.begin(),q0);
    } else {
        throw PowsyblException(stdcxx::format("Bus %1% should contain at least one node", getId()));
    }

    return *this;
}

void CalculatedBus::buildConnectableTerminalsCache() {
    
    m_connectableTerminals.clear();
    m_connectableTerminals = m_connectedTerminals;

    //Go through NBK bus topology looking after a connectable bus that would match this bus
    for (const auto& node : m_voltageLevel.get().getNodeBreakerView().getNodes()) {
        const auto& refNodeTerminal = m_voltageLevel.get().getNodeBreakerView().getTerminal(node);
        if (refNodeTerminal) {
            const auto& connectableBus = refNodeTerminal.get().getBusView().getConnectableBus();
            auto& nodeTerminal = dynamic_cast<NodeTerminal&>(refNodeTerminal.get());
            if (static_cast<bool>(connectableBus) && stdcxx::areSame(connectableBus.get(), *this)) {
                //This bus is a connectable bus for that Node:
                //add it in the connectableTerminals ,if not already in it

                auto it = std::find_if(m_connectableTerminals.begin(), m_connectableTerminals.end(), [&nodeTerminal](const std::reference_wrapper<NodeTerminal>& ter) {
                    return stdcxx::areSame(nodeTerminal, ter.get());
                });
                if (it==m_connectableTerminals.end()) {
                // not already present -> add in the list
                    m_connectableTerminals.emplace_back(std::ref(nodeTerminal));
                }

            }
            //ignore if no connectable bus
        }
    }

}

}  // namespace iidm

}  // namespace powsybl
