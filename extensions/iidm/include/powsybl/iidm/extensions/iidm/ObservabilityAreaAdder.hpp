/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREAADDER_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREAADDER_HPP

#include <powsybl/iidm/ExtensionAdder.hpp>

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

#include <map>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class ObservabilityAreaAdder : public ExtensionAdder {
public:
    /**
     * Constructor
     */
    explicit ObservabilityAreaAdder(Extendable& extendable);

    /**
     * Copy constructor
     */
    ObservabilityAreaAdder(const ObservabilityAreaAdder&) = default;

    /**
     * Move constructor
     */
    ObservabilityAreaAdder(ObservabilityAreaAdder&&) noexcept = default;

    /**
     * Destructor
     */
    ~ObservabilityAreaAdder() noexcept override = default;

    /**
     * Copy assignment operator
     */
    ObservabilityAreaAdder& operator=(const ObservabilityAreaAdder&) = delete;

    /**
     * Move assignment operator
     */
    ObservabilityAreaAdder& operator=(ObservabilityAreaAdder&&) = delete;

    /**
     * Set observability area by electrical bus. Must be used ONLY if observability areas are consistent with the current topology.
     * If the observability areas are NOT consistent, use withObservabilityAreaByNodes() or withObservabilityAreaByBusBreakerViewBuses()
     */
    ObservabilityAreaAdder& withObservabilityAreaByBusViewBus(const std::string& busViewBusId, unsigned long observabilityAreaNumber, 
                                                                const ObservabilityArea::ObservabilityStatus& status);

    ObservabilityAreaAdder& withObservabilityAreaByBusBreakerViewBuses(const std::set<std::string>& busBreakerViewBusIds, unsigned long observabilityAreaNumber, 
                                                                        const ObservabilityArea::ObservabilityStatus& status);

    ObservabilityAreaAdder& withObservabilityAreaByNodes(const std::set<unsigned long>& nodes, unsigned long observabilityAreaNumber, 
                                                                        const ObservabilityArea::ObservabilityStatus& status);



private:  // ExtensionAdder
    std::unique_ptr<Extension> createExtension(Extendable& extendable) const override;


    std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics> m_observabilityAreaByBusViewBus;
    std::map<std::string, ObservabilityArea::AreaCharacteristics::Characteristics> m_observabilityAreaByBusBreakerViewBus;
    std::map<unsigned long, ObservabilityArea::AreaCharacteristics::Characteristics> m_observabilityAreaByNodes;

    std::vector<std::set<unsigned long>> m_nodesByBus;
    std::vector<std::set<std::string>> m_busBreakerViewBusesByBusViewBus;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREAADDER_HPP
