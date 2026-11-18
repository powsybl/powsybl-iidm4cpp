/**
 * Copyright (c) 2018, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_CALCULATEDBUS_HPP
#define POWSYBL_IIDM_CALCULATEDBUS_HPP

#include <functional>
#include <vector>

#include <powsybl/iidm/Bus.hpp>
#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

class VoltageLevel;
class NodeTerminal;

/**
 * A Bus implementation used in BusBreakerView and BusView of a NodeBreaker VoltageLevel
 */
class CalculatedBus : public Bus {
public: // Bus
    double getAngle() const override;

    stdcxx::CReference<Component> getConnectedComponent() const override;

    stdcxx::Reference<Component> getConnectedComponent() override;

    unsigned long getConnectedTerminalCount() const override;

    stdcxx::const_range<Terminal> getConnectedTerminals() const override;

    stdcxx::range<Terminal> getConnectedTerminals() override;

    stdcxx::range<Terminal> getConnectableTerminals();

    stdcxx::CReference<Component> getSynchronousComponent() const override;

    stdcxx::Reference<Component> getSynchronousComponent() override;

    double getV() const override;

    const VoltageLevel& getVoltageLevel() const override;

    VoltageLevel& getVoltageLevel() override;

    Bus& setAngle(double angle) override;

    void setConnectedComponentNumber(const stdcxx::optional<unsigned long>& connectedComponentNumber) override;

    void setSynchronousComponentNumber(const stdcxx::optional<unsigned long>& synchronousComponentNumber) override;

    Bus& setV(double v) override;

    void visitConnectedOrConnectableEquipments(TopologyVisitor& visitor) override;

    double getFictitiousP0() const override;

    double getFictitiousQ0() const override;

    Bus& setFictitiousP0(double p0) override;

    Bus& setFictitiousQ0(double q0) override;

public:
    /**
     * Create a new CalculatedBus from a list of NodeTerminal references
     * @param id the ID of this bus
     * @param name the name of this bus
     * @param fictious the fictitious status of this bus
     * @param voltageLevel the voltage level of this bus
     * @param nodes the list of nodes this bus connects
     * @param terminals the list of NodeTerminal references which are connected to this bus
     */
    CalculatedBus(const std::string& id, const std::string& name, bool fictitious, VoltageLevel& voltageLevel, const std::vector<unsigned long>& nodes, std::vector<std::reference_wrapper<NodeTerminal> >&& terminals);

    ~CalculatedBus() noexcept override = default;

    /**
     * Invalidate this bus after the voltage level topology changed
     */
    void invalidate();

private:
    static stdcxx::CReference<NodeTerminal> findTerminal(const VoltageLevel& voltageLevel, const std::vector<unsigned long>& nodes, const std::vector<std::reference_wrapper<NodeTerminal> >& terminals);

private:
    void checkValidity() const;

    void buildConnectableTerminalsCache();

private:
    stdcxx::Reference<VoltageLevel> m_voltageLevel;

    bool m_valid = true;

    /**
     * list of connected NodeTerminals this Calculated is build from
     */
    std::vector<std::reference_wrapper<NodeTerminal> > m_connectedTerminals;

    /**
     * list of NodeTerminals this bus is connected or connectable.
     * This list is computed once, by looking into the nodebreaker's topology BusView after eligible Connectable Bus
     */
    std::vector<std::reference_wrapper<NodeTerminal>> m_connectableTerminals;

    stdcxx::CReference<NodeTerminal> m_terminalRef;

    std::set<unsigned long> m_nodes;
};

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_CALCULATEDBUS_HPP
