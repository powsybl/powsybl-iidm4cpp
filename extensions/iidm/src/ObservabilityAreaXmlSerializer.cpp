/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/ObservabilityAreaXmlSerializer.hpp>

#include <powsybl/iidm/Enum.hpp>

#include <powsybl/iidm/converter/xml/NetworkXmlReaderContext.hpp>
#include <powsybl/iidm/converter/xml/NetworkXmlWriterContext.hpp>
#include <powsybl/iidm/converter/xml/TopologyLevelXmlUtil.hpp>

#include <powsybl/iidm/extensions/iidm/Constants.hpp>
#include <powsybl/iidm/extensions/iidm/ObservabilityArea.hpp>
#include <powsybl/iidm/extensions/iidm/ObservabilityAreaAdder.hpp>

#include <powsybl/xml/XmlStreamException.hpp>
#include <powsybl/xml/XmlStreamReader.hpp>
#include <powsybl/xml/XmlStreamWriter.hpp>

#include <boost/algorithm/string.hpp>
#include <boost/algorithm/string/join.hpp>
#include <boost/range/adaptor/transformed.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

ObservabilityAreaXmlSerializer::ObservabilityAreaXmlSerializer() :
    converter::xml::AbstractExtensionXmlSerializer("observabilityArea", "network", "oa", "http://www.powsybl.org/schema/iidm/ext/observability_area/1_0") {
}

bool ObservabilityAreaXmlSerializer::isSerializable(const Extension& extension) const {
    const auto& observabilityAreaExtension = safeCast<ObservabilityArea>(extension);

    return !observabilityAreaExtension.getObservabilityAreas().empty();
}

Extension& ObservabilityAreaXmlSerializer::read(Extendable& extendable, converter::xml::NetworkXmlReaderContext& context) const {
    if (!stdcxx::isInstanceOf<VoltageLevel>(extendable)) {
        throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<VoltageLevel>()));
    }
    const auto& vl = dynamic_cast<const VoltageLevel&>(extendable);

    auto observabilityAreaAdder = extendable.newExtension<ObservabilityAreaAdder>();

    context.getReader().getAttributeValue<bool>(CONSISTENT_WITH_TOPOLOGY); //Just read the attribute to check if present.
    context.getReader().readUntilEndElement("observabilityArea", [&vl, &observabilityAreaAdder, &context]() {
        if (context.getReader().getLocalName() == "bus") {
            setObservabilityArea(vl.getTopologyKind(), observabilityAreaAdder, context);
        } else {
            throw PowsyblException(stdcxx::format("Unexpected element: %1%", context.getReader().getLocalName()));
        }
    });

    observabilityAreaAdder.add();

    return extendable.getExtension<ObservabilityArea>();
}

void ObservabilityAreaXmlSerializer::write(const Extension& extension, converter::xml::NetworkXmlWriterContext& context) const {
    const auto& observabilityArea = safeCast<ObservabilityArea>(extension);
    xml::XmlStreamWriter& writer = context.getWriter();
    const auto& vl = observabilityArea.getExtendable<VoltageLevel>().get();

    writer.writeAttribute(CONSISTENT_WITH_TOPOLOGY, observabilityArea.isConsistentWithTopology());

    TopologyLevel topologyLevel = converter::xml::TopologyLevelXmlUtil::determineTopologyLevel(vl, context);
    // context.getOptions().getTopologyLevel() ???
    switch (topologyLevel) {
        case TopologyLevel::NODE_BREAKER:
            writeInConfiguredTopology(context, observabilityArea, vl);
            break;
        case TopologyLevel::BUS_BREAKER: {
            TopologyKind topologyKind = vl.getTopologyKind();
            if (topologyKind == TopologyKind::NODE_BREAKER) {
                writeInCalculatedTopology(context, observabilityArea, vl);
            } else if (topologyKind == TopologyKind::BUS_BREAKER) {
                writeInConfiguredTopology(context, observabilityArea, vl);
            }
            break;
        }
        case TopologyLevel::BUS_BRANCH:
            writeInCalculatedTopology(context, observabilityArea, vl);
            break;
        default:
            throw powsybl::xml::XmlStreamException(stdcxx::format("Unexpected TopologyLevel value: %1%", topologyLevel));
    }

}


void ObservabilityAreaXmlSerializer::writeInConfiguredTopology(converter::xml::NetworkXmlWriterContext& context, const ObservabilityArea& observabilityArea, const VoltageLevel& voltageLevel) const {
    const auto& topologyKind = voltageLevel.getTopologyKind();
    auto areaCharacteristics = observabilityArea.getObservabilityAreas();
    //getObservabilityAreas result is sorted by busView bus Id :
    //busbreaker -> Sort by "first" bus-breaker bus id
    //nodebreaker -> Sort by "first" node
    switch(topologyKind) {
        case TopologyKind::NODE_BREAKER: {
            std::sort(areaCharacteristics.begin(), areaCharacteristics.end(), [](const stdcxx::CReference<ObservabilityArea::AreaCharacteristics>& area1, const stdcxx::CReference<ObservabilityArea::AreaCharacteristics>& area2) {
                const auto& nodes1 = area1.get().getNodeBreakerData().getNodes();
                const auto& nodes2 = area2.get().getNodeBreakerData().getNodes();
                if(nodes1.empty()) {
                    return true;
                }
                if(nodes2.empty()) {
                    return false;
                }
                return *nodes1.begin() < *nodes2.begin();
            });
            break;
        }
        case TopologyKind::BUS_BREAKER: {
            std::sort(areaCharacteristics.begin(), areaCharacteristics.end(), [](const stdcxx::CReference<ObservabilityArea::AreaCharacteristics>& area1, const stdcxx::CReference<ObservabilityArea::AreaCharacteristics>& area2) {
                const auto& buses1 = area1.get().getBusBreakerData().getBusIds();
                const auto& buses2 = area2.get().getBusBreakerData().getBusIds();
                std::string bus1 = (!buses1.empty()) ? *buses1.begin() : "";
                std::string bus2 = (!buses2.empty()) ? *buses2.begin() : "";
                return bus1 < bus2;
            });
            break;
        }
        default :
            throw powsybl::xml::XmlStreamException(stdcxx::format("Unexpected TopologyKind value: %1%", topologyKind));
    }

    // now "sorted" areaCharacteristics :
    const auto& mapperNode = [](unsigned long node) { return std::to_string(node); };

    for (const auto& area : areaCharacteristics) {
        context.getWriter().writeStartElement(getNamespacePrefix(), "bus");

        switch(topologyKind) {
            case TopologyKind::BUS_BREAKER: {
                context.getWriter().writeArrayAttribute("ids", area.get().getBusBreakerData().getBusIds());
                break;
            }
            case TopologyKind::NODE_BREAKER: {
                context.getWriter().writeAttribute("nodes", boost::algorithm::join(area.get().getNodeBreakerData().getNodes() | boost::adaptors::transformed(mapperNode), ","));
                break;
            }
            default:
                throw powsybl::xml::XmlStreamException(stdcxx::format("Unexpected TopologyKind value: %1%", topologyKind));
        }

        context.getWriter().writeAttribute(AREA_NUMBER, area.get().getAreaNumber());
        context.getWriter().writeAttribute(STATUS, Enum::toString(area.get().getStatus()));

        context.getWriter().writeEndElement();
    }

}

void ObservabilityAreaXmlSerializer::writeInCalculatedTopology(converter::xml::NetworkXmlWriterContext& context, const ObservabilityArea& area, const VoltageLevel& voltageLevel) const {
    TopologyLevel topologyLevel = converter::xml::TopologyLevelXmlUtil::determineTopologyLevel(voltageLevel, context);

    for(const auto& bus : voltageLevel.getBusView().getBuses()) {
        std::string busId = bus.getId();
        const auto& characteristics = area.getBusView().getObservabilityArea(busId, false);
        if(static_cast<bool>(characteristics)) {
            context.getWriter().writeStartElement(getNamespacePrefix(), "bus");

            switch(topologyLevel) {
                case TopologyLevel::BUS_BREAKER: {
                    context.getWriter().writeArrayAttribute("ids", voltageLevel.getBusBreakerView().getBusesIdsFromBusViewBusId(busId));
                    break;
                }
                case TopologyLevel::BUS_BRANCH: {
                    context.getWriter().writeAttribute("id", busId);
                    break;
                }
                case TopologyLevel::NODE_BREAKER :
                default:
                    throw powsybl::xml::XmlStreamException(stdcxx::format("Unexpected TopologyLevel value: ", topologyLevel));
            }

            context.getWriter().writeAttribute(AREA_NUMBER, characteristics.get().getAreaNumber());
            context.getWriter().writeAttribute(STATUS, Enum::toString(characteristics.get().getStatus()));

            context.getWriter().writeEndElement();
        }
    }
}

void ObservabilityAreaXmlSerializer::setObservabilityArea(const TopologyKind& topologyKind, ObservabilityAreaAdder& adder, converter::xml::NetworkXmlReaderContext& context) {
    const auto& areaNumber = context.getReader().getAttributeValue<unsigned long>(AREA_NUMBER);
    const auto& status = Enum::fromString<ObservabilityArea::ObservabilityStatus>(context.getReader().getAttributeValue(STATUS));

    if (topologyKind == TopologyKind::NODE_BREAKER) {
        std::set<unsigned long> nodesValue;
        std::set<std::string> nodes;
        const std::string& strNodes = context.getReader().getAttributeValue("nodes");
        boost::algorithm::split(nodes, strNodes, [](char c) { return c == ','; });
        for(const auto& nodeStr : nodes) {
            unsigned long node = std::stoul(nodeStr);
            nodesValue.emplace(node);
        }
        adder.withObservabilityAreaByNodes(nodesValue, areaNumber, status);
    } else if (topologyKind == TopologyKind::BUS_BREAKER) {
        const std::string& busId = context.getReader().getOptionalAttributeValue("id", "");
        std::list<std::string> busesId = context.getReader().getOptionalArrayAttributeValue("ids", "");

        std::set<std::string> busesStr;
        if(busId.empty()) {
            for (const auto& bus : busesId) {
                busesStr.emplace(bus);
            }
        } else {
            busesStr.emplace(busId);
        }

        adder.withObservabilityAreaByBusBreakerViewBuses(busesStr, areaNumber, status);
    }



}


}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
