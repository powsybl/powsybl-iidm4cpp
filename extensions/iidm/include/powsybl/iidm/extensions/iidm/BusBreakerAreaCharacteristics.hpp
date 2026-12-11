/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKERAREACHARACTERISTICS_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKERAREACHARACTERISTICS_HPP

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class BusBreakerObservabilityArea;

class BusBreakerAreaCharacteristics : public ObservabilityArea::AreaCharacteristics {
public:
    virtual ~BusBreakerAreaCharacteristics() noexcept = default;
    BusBreakerAreaCharacteristics(BusBreakerObservabilityArea& owner, const Characteristics& characteristics, const std::set<std::string>& buses);

    class NodeBreakerDataImpl : public ObservabilityArea::AreaCharacteristics::NodeBreakerData {
        public:
        virtual ~NodeBreakerDataImpl() noexcept = default;
        /**
         * The list of nodes that make up the snapshot bus
         */
        virtual const std::set<unsigned long>& getNodes() const override;
    };

    /**
     * Data related to bus breaker topology
     */
    class BusBreakerDataImpl : public ObservabilityArea::AreaCharacteristics::BusBreakerData {
        public:
        virtual ~BusBreakerDataImpl() noexcept = default;
        explicit BusBreakerDataImpl(BusBreakerAreaCharacteristics& owner);

        /**
         * The list of "bus-breaker" buses that make up the snapshot bus
         */
        virtual const std::set<std::string>& getBusIds() const override;

        private:
        BusBreakerAreaCharacteristics& m_ownerAreaCharacteristics;
    };

    /**
     * The terminals which are part of this snapshot bus
     */
    virtual std::vector<stdcxx::CReference<Terminal>> getTerminals() const override;

    /**
     * Information of this snapshot bus specific to the node-breaker topology level 
     */
    virtual const NodeBreakerData& getNodeBreakerData() const override; 

    /**
     * Information of this snapshot bus specific to the bus-breaker topology level.
     */
    virtual const BusBreakerData& getBusBreakerData() const override;    

private:
    std::set<std::string> m_buses;
    NodeBreakerDataImpl m_nodeBreakerData;
    BusBreakerDataImpl m_busBreakerData;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_BUSBREAKERAREACHARACTERISTICS_HPP

