/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineCouplingsXmlSerializer.hpp>

#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/Network.hpp>

#include <powsybl/iidm/converter/xml/IidmXmlVersion.hpp>
#include <powsybl/iidm/converter/xml/NetworkXmlReaderContext.hpp>
#include <powsybl/iidm/converter/xml/NetworkXmlWriterContext.hpp>
#include <powsybl/iidm/converter/xml/VersionsCompatibity.hpp>
#include <powsybl/iidm/extensions/iidm/LineCouplings.hpp>
#include <powsybl/iidm/extensions/iidm/LineCouplingsAdder.hpp>
#include <powsybl/iidm/extensions/iidm/MutualCouplingAdder.hpp>

#include <powsybl/xml/XmlStreamReader.hpp>
#include <powsybl/xml/XmlStreamWriter.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineCouplingsXmlSerializer::LineCouplingsXmlSerializer() :
    AbstractVersionableExtensionXmlSerializer("lineCouplings", "network", "lmc",
        converter::xml::ExtensionXmlVersions({
            {"http://www.powsybl.org/schema/iidm/ext/line_couplings/1_0", "lmc", "lineCouplings",
            converter::xml::IidmXmlVersion::V1_17(), {1,0}}
        })){
}

bool LineCouplingsXmlSerializer::isSerializable(const Extension& extension) const {
    const auto& couplings = safeCast<LineCouplings>(extension);
    return !couplings.getMutualCouplings().empty();
}

Extension& LineCouplingsXmlSerializer::read(Extendable& extendable, converter::xml::NetworkXmlReaderContext& context) const {
    if (!stdcxx::isInstanceOf<Network>(extendable)) {
        throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<Network>()));
    }
    auto& network = dynamic_cast<Network&>(extendable);
    extendable.newExtension<LineCouplingsAdder>().add();
    auto& lineCouplings = extendable.getExtension<LineCouplings>();

    context.getReader().readUntilEndElement(getExtensionName(), [&lineCouplings, &network, &context]() {
        if (context.getReader().getLocalName() == "mutualCoupling") {
            const std::string& line1Id = context.getReader().getAttributeValue("line1");
            const std::string& line2Id = context.getReader().getAttributeValue("line2");
            auto r = context.getReader().getAttributeValue<double>("r");
            auto x = context.getReader().getAttributeValue<double>("x");

            //Optional Line Segments:
            auto line1Segment = readSegment(context, "line1Start", "line1End");
            auto line2Segment = readSegment(context, "line2Start", "line2End");

            Line& line1 = network.getLine(line1Id);
            Line& line2 = network.getLine(line2Id);

            lineCouplings.newMutualCoupling()
                            .withLine1(line1)
                            .withLine2(line2)
                            .withR(r)
                            .withX(x)
                            .withLine1Segment(line1Segment)
                            .withLine2Segment(line2Segment)
                            .add();
        } else {
            throw PowsyblException(stdcxx::format("Unexpected element: %1%", context.getReader().getLocalName()));
        }
    });

    return lineCouplings;
}

void LineCouplingsXmlSerializer::write(const Extension& extension, converter::xml::NetworkXmlWriterContext& context) const {
    const auto& lineCouplings = safeCast<LineCouplings>(extension);
    xml::XmlStreamWriter& writer = context.getWriter();

    for (const auto& mc : lineCouplings.getMutualCouplings()) {
        writer.writeStartElement(getNamespacePrefix(), "mutualCoupling");

        writer.writeAttribute("line1", mc.getLine1().getId());
        writer.writeAttribute("line2", mc.getLine2().getId());
        writer.writeAttribute("r", mc.getR());
        writer.writeAttribute("x", mc.getX());

        writer.writeOptionalAttribute("line1Start", mc.getLine1Segment().m_start, 0.0);
        writer.writeOptionalAttribute("line1End", mc.getLine1Segment().m_end, 1.0);
        writer.writeOptionalAttribute("line2Start", mc.getLine2Segment().m_start, 0.0);
        writer.writeOptionalAttribute("line2End", mc.getLine2Segment().m_end, 1.0);

        writer.writeEndElement();
    }
}

LineSegment LineCouplingsXmlSerializer::readSegment(converter::xml::NetworkXmlReaderContext& context, const std::string& startAttributeName, const std::string& endAttributeName) {
    double start = context.getReader().getOptionalAttributeValue(startAttributeName, 0.0);
    double end = context.getReader().getOptionalAttributeValue(endAttributeName, 1.0);

    return {start, end};
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

