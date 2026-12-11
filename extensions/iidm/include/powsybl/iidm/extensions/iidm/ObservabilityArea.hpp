/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREA_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREA_HPP

#include <powsybl/iidm/Extension.hpp>

#include <powsybl/stdcxx/range.hpp>

#include <map>

namespace powsybl {

namespace iidm {

class Terminal;
class VoltageLevel;

namespace extensions {

namespace iidm {

class ObservabilityArea : public Extension {
public:
    ~ObservabilityArea() noexcept override = default;

    /**
     * A bus can be either :
     *  - observable, and inside an observable area
     *  - observable, but at the border of an observable area
     *  (The distinction with the plain observalbe status is important because the injection at the border should be considered unobservable)
     *  -non observable
     */
    enum class ObservabilityStatus : unsigned char {
        OBSERVABLE,
        NON_OBSERVABLE,
        BORDER
    };

    /**
     * Provides information about the observable or unobservable area for one bus,
     * as identified at the time of computation, which will be called "snapshot" bus
     */
    class AreaCharacteristics {
    public:
        virtual ~AreaCharacteristics() noexcept = default;

        struct Characteristics {
            unsigned long areaNumber;
            ObservabilityStatus status;
        };

        /**
         * Data related to nodebreaker topology
         */
        class NodeBreakerData {
        public:
            virtual ~NodeBreakerData() noexcept = default;
            /**
             * The list of nodes that make up the snapshot bus
             */
            virtual const std::set<unsigned long>& getNodes() const = 0;
        };

        /**
         * Data related to bus breaker topology
         */
        class BusBreakerData {
        public:
            virtual ~BusBreakerData() noexcept = default;
            /**
             * The list of "bus-breaker" buses that make up the snapshot bus
             */
            virtual const std::set<std::string>& getBusIds() const = 0;
        };

        /**
         * Get the observable/unobservable area number, depending on the observability status of the snapshot bus
         */
        virtual unsigned long getAreaNumber() const;

        /**
         * The observability status for this snapshot bus
         */
        virtual const ObservabilityStatus& getStatus() const;

        /**
         * The terminals which are part of this snapshot bus
         */
        virtual std::vector<stdcxx::CReference<Terminal>> getTerminals() const = 0;

        /**
         * Information of this snapshot bus specific to the node-breaker topology level
         */
        virtual const NodeBreakerData& getNodeBreakerData() const = 0;

        /**
         * Information of this snapshot bus specific to the bus-breaker topology level.
         */
        virtual const BusBreakerData& getBusBreakerData() const = 0;

        const Characteristics& getCharacteristics() const;

    protected:
        AreaCharacteristics(ObservabilityArea& owner, const Characteristics& characteristics);

        ObservabilityArea& m_ownerArea;

        Characteristics m_characteristics;
    };

    /**
     * Access to observable areas for nodes of the node-breaker topology
     */
    class NodeBreakerView {
    public:
        virtual ~NodeBreakerView() noexcept = default;
        explicit NodeBreakerView(ObservabilityArea& owner);

        virtual std::map<unsigned long, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByNode() const = 0;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(unsigned long node) const = 0;

    protected:
        ObservabilityArea& m_ownerArea;
    };

    /**
     * Access to observable areas for buses of the current bus-breaker topology
     */
    class BusView {
    public:
        virtual ~BusView() noexcept = default;
        explicit BusView(ObservabilityArea& owner);

        virtual std::map<std::string, stdcxx::CReference<AreaCharacteristics>> getObservabilityAreaByBus(bool throwException = true) const = 0;
        virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const std::string& busId, bool throwException = true) const = 0;
    
    protected:
        ObservabilityArea& m_ownerArea;
    };

    /**
     * Access to observable areas for buses of the current topology
     */
    class BusBreakerView : public BusView {
    public:
        virtual ~BusBreakerView() noexcept = default;
        explicit BusBreakerView(ObservabilityArea& owner);
    };

    const std::string& getName() const override;

    const std::type_index& getType() const override;

    /**
     * Access to observalbe areas for nodes of the node-breaker topology
     */
    virtual const NodeBreakerView& getNodeBreakerView() const = 0;

    /**
     * Access to observable areas for buses of the current bus-breaker topology
     * 
     * If a bus does not map correctly to a "snapshot" bus it may throw an exception
     */
    virtual const BusBreakerView& getBusBreakerView() const = 0;

    /**
     * Access to observable areas for buses of the current topology
     * 
     * If a bus does not map correctly to a "snapshot" bus it may throw an exception
     */
    virtual const BusView& getBusView() const = 0;

    /**
     * The area for one given terminal
     * 
     * Unlike methods of bus views or bus-breaker views, this method allow to retrieve the area even when topology have changed.
     */
    virtual stdcxx::CReference<AreaCharacteristics> getObservabilityArea(const Terminal& terminal) const = 0;

    virtual std::vector<stdcxx::CReference<AreaCharacteristics>> getObservabilityAreas() const = 0;

    /**
     * Test if the snapshot buses are consistent with the current topology buses.
     */
    virtual bool isConsistentWithTopology() const = 0;

protected:
    explicit ObservabilityArea(VoltageLevel& voltageLevel);

private: 
    void assertExtendable(const stdcxx::Reference<Extendable>& extendable) const override;
};

std::ostream& operator<<(std::ostream& stream, const ObservabilityArea::ObservabilityStatus& value);

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_OBSERVABILITYAREA_HPP

