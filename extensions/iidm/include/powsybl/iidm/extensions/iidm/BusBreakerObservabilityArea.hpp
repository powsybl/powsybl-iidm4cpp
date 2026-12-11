/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKEROBSERVABILITYAREA_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKEROBSERVABILITYAREA_HPP

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

#include <powsybl/iidm/extensions/iidm/BusBreakerAreaCharacteristics.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class BusBreakerObservabilityArea : public ObservabilityArea {
public:
    ~BusBreakerObservabilityArea() noexcept override = default;


   class NodeBreakerViewImpl : public ObservabilityArea::NodeBreakerView {
    public:
        virtual ~NodeBreakerViewImpl() noexcept = default;
        explicit NodeBreakerViewImpl(BusBreakerObservabilityArea& owner);

        virtual std::map<unsigned long, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByNode() const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(unsigned long node) const override;

    };

    class BusBreakerViewImpl : public ObservabilityArea::BusBreakerView {
    public:
        virtual ~BusBreakerViewImpl() noexcept = default;
        BusBreakerViewImpl(BusBreakerObservabilityArea& owner, const std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>>& observabilityAreas);

        virtual std::map<std::string, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByBus(bool throwException = true) const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, bool throwException = true) const override;

    private:
        std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>> m_observabilityAreas;
        friend class BusBreakerObservabilityArea;
        friend class BusViewImpl;
    };

    class BusViewImpl : public ObservabilityArea::BusView {
    public:
        virtual ~BusViewImpl() noexcept = default;
        explicit BusViewImpl(BusBreakerObservabilityArea& owner);

        virtual std::map<std::string, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByBus(bool throwException = true) const override;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, bool throwException = true) const override;
    
    private:
        void handleNotExistingBusError(const std::string& busId, bool throwException) const;
        void handleOverridingObservabilityAreaError(const std::string& busId, bool throwException) const;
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
    BusBreakerObservabilityArea(VoltageLevel& voltageLevel, const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusView,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusBreakerView,
                                                            const std::vector<std::set<std::string>>& busBreakerViewBusesByBus);
    friend class ObservabilityAreaAdder;

private: 
    std::map<std::string, std::shared_ptr<BusBreakerAreaCharacteristics>> convert(VoltageLevel& voltageLevel, const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusView,
                                                            const std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics>& observabilityAreaByBusBreakerView,
                                                            const std::vector<std::set<std::string>>& busBreakerViewBusesByBus);

    NodeBreakerViewImpl m_nodeBreakerView;
    BusBreakerViewImpl m_busBreakerView;
    BusViewImpl m_busView;
};


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKEROBSERVABILITYAREA_HPP

