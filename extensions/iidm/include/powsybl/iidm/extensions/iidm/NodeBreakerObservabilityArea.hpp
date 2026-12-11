/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKEROBSERVABILITYAREA_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKEROBSERVABILITYAREA_HPP

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

#include <powsybl/iidm/extensions/iidm/NodeBreakerAreaCharacteristics.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class NodeBreakerObservabilityArea : public ObservabilityArea {
public:
    ~NodeBreakerObservabilityArea() noexcept override = default;


   class NodeBreakerViewImpl : public ObservabilityArea::NodeBreakerView {
    public:
        virtual ~NodeBreakerViewImpl() noexcept = default;
        NodeBreakerViewImpl(NodeBreakerObservabilityArea& owner, const std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>>& observabilityAreas);

        virtual std::map<unsigned long, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByNode() const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(unsigned long node) const override;

    private:
        std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>> m_observabilityAreas;
        friend class NodeBreakerObservabilityArea;
    };

    class BusBreakerViewImpl : public ObservabilityArea::BusBreakerView {
    public:
        virtual ~BusBreakerViewImpl() noexcept = default;
        explicit BusBreakerViewImpl(NodeBreakerObservabilityArea& owner);

        virtual std::map<std::string, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByBus(bool throwException = true) const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, bool throwException = true) const override;

    };

    class BusViewImpl : public ObservabilityArea::BusView {
    public:
        virtual ~BusViewImpl() noexcept = default;
        explicit BusViewImpl(NodeBreakerObservabilityArea& owner);

        virtual std::map<std::string, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByBus(bool throwException = true) const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, bool throwException = true) const override;
    };

    /**
     * Access to observable areas for nodes of the node-breaker topology
     */
    virtual const NodeBreakerView& getNodeBreakerView() const override;

    /**
     * Access to observable areas for buses of the current bus-breaker topology
     * 
     * If a bus does not map correctly to a "snapshot" bus it may throw an exception
     */
    virtual const BusBreakerView& getBusBreakerView() const override;

    /**
     * Access to observable areas for buses of the current topology
     * 
     * If a bus does not map correctly to a "snapshot" bus it may throw an exception
     */
    virtual const BusView& getBusView() const override;

    /**
     * The area for one given terminal
     * 
     * Unlike methods of bus views or bus-breaker views, this method allow to retrieve the area even when topology have changed.
     */
    virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const Terminal& terminal) const override;

    virtual std::vector<stdcxx::CReference<AreaCharacteristics>> getObservabilityAreas() const override;

    /**
     * Test if the snapshot buses are consistent with the current topology buses.
     */
    virtual bool isConsistentWithTopology() const override;

protected:
    NodeBreakerObservabilityArea(VoltageLevel& voltageLevel, const std::map<unsigned long, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByNode,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBus,
                                                            const std::vector<std::set<unsigned long>>& nodesByBus);
    friend class ObservabilityAreaAdder;

private: 
    std::map<unsigned long, std::shared_ptr<NodeBreakerAreaCharacteristics>> convert(VoltageLevel& voltageLevel, const std::map<unsigned long, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByNode,
                                                                    const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBus,
                                                                    const std::vector<std::set<unsigned long>>& nodesByBus);

    stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, const std::set<unsigned long>& nodes, bool throwException);

    void handleIncompleteObservabilityAreaError(const std::string& busId, bool throwException);
    void handleOverridingObservabilityArea(const std::string& busId, bool throwException);

    NodeBreakerViewImpl m_nodeBreakerView;
    BusBreakerViewImpl m_busBreakerView;
    BusViewImpl m_busView;
};


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKEROBSERVABILITYAREA_HPP

