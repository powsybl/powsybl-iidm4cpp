/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKERAREACHARACTERISTICS_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKERAREACHARACTERISTICS_HPP

#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class NodeBreakerObservabilityArea;

class NodeBreakerAreaCharacteristics : public ObservabilityArea::AreaCharacteristics {
public:
    virtual ~NodeBreakerAreaCharacteristics() noexcept = default;
    NodeBreakerAreaCharacteristics(NodeBreakerObservabilityArea& owner, const Characteristics& characteristics, const std::set<unsigned long>& nodes);

    class NodeBreakerDataImpl : public ObservabilityArea::AreaCharacteristics::NodeBreakerData {
        public:
        virtual ~NodeBreakerDataImpl() noexcept = default;
        explicit NodeBreakerDataImpl(NodeBreakerAreaCharacteristics& owner);
        /**
         * The list of nodes that make up the snapshot bus
         */
        virtual const std::set<unsigned long>& getNodes() const override;

        private:
        NodeBreakerAreaCharacteristics& m_ownerAreaCharacteristics;
    };

    /**
     * Data related to bus breaker topology
     */
    class BusBreakerDataImpl : public ObservabilityArea::AreaCharacteristics::BusBreakerData {
        public:
        virtual ~BusBreakerDataImpl() noexcept = default;
        /**
         * The list of "bus-breaker" buses that make up the snapshot bus
         */
        virtual const std::set<std::string>& getBusIds() const override;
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
    std::set<unsigned long> m_nodes;
    NodeBreakerDataImpl m_nodeBreakerData;
    BusBreakerDataImpl m_busBreakerData;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_NODEBREAKERAREACHARACTERISTICS_HPP

