/**
 * Copyright (c) 2025, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineFortescueXmlSerializer.hpp>

#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/converter/xml/NetworkXmlReaderContext.hpp>
#include <powsybl/iidm/converter/xml/NetworkXmlWriterContext.hpp>
#include <powsybl/iidm/extensions/iidm/Constants.hpp>
#include <powsybl/iidm/extensions/iidm/LineFortescue.hpp>
#include <powsybl/iidm/extensions/iidm/LineFortescueAdder.hpp>
#include <powsybl/xml/XmlStreamReader.hpp>
#include <powsybl/xml/XmlStreamWriter.hpp>

#include <iostream>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineFortescueXmlSerializer::LineFortescueXmlSerializer() :
    AbstractVersionableExtensionXmlSerializer("lineFortescue", "network", "lf",
        converter::xml::ExtensionXmlVersions({
            {"http://www.powsybl.org/schema/iidm/ext/line_fortescue/1_0", "lf", "lineFortescue",
            converter::xml::IidmXmlVersion::V1_0(), converter::xml::IidmXmlVersion::V1_17(), {1,0}},
            {"http://www.powsybl.org/schema/iidm/ext/line_fortescue/1_1", "lf", "lineFortescue",
            converter::xml::IidmXmlVersion::V1_17(), {1,1}}
        })){
}

Extension& LineFortescueXmlSerializer::read(Extendable& extendable, converter::xml::NetworkXmlReaderContext& context) const {
    if (!stdcxx::isInstanceOf<Line>(extendable)) {
         throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<Line>()));
    }

    const xml::XmlStreamReader& reader = context.getReader();
    double rz = reader.getOptionalAttributeValue(FORTESCUE_RZ, stdcxx::nan());
    double xz = reader.getOptionalAttributeValue(FORTESCUE_XZ, stdcxx::nan());

    double g1z = stdcxx::nan();
    double b1z = stdcxx::nan();
    double g2z = stdcxx::nan();
    double b2z = stdcxx::nan();
    const auto& extensionVersion = getExtensionVersionImported(context);
    if (extensionVersion >= versionOf("1.1")) {
        g1z = reader.getOptionalAttributeValue(FORTESCUE_G1Z, stdcxx::nan());
        b1z = reader.getOptionalAttributeValue(FORTESCUE_B1Z, stdcxx::nan());
        g2z = reader.getOptionalAttributeValue(FORTESCUE_G2Z, stdcxx::nan());
        b2z = reader.getOptionalAttributeValue(FORTESCUE_B2Z, stdcxx::nan());
    }

    bool openPhaseA = reader.getOptionalAttributeValue(OPEN_PHASE_A, false);
    bool openPhaseB = reader.getOptionalAttributeValue(OPEN_PHASE_B, false);
    bool openPhaseC = reader.getOptionalAttributeValue(OPEN_PHASE_C, false);

    extendable.newExtension<LineFortescueAdder>()
                .withRz(rz)
                .withXz(xz)
                .withG1z(g1z)
                .withB1z(b1z)
                .withG2z(g2z)
                .withB2z(b2z)
                .withOpenPhaseA(openPhaseA)
                .withOpenPhaseB(openPhaseB)
                .withOpenPhaseC(openPhaseC)
                .add();
    return extendable.getExtension<LineFortescue>();
}

void LineFortescueXmlSerializer::write(const Extension& extension, converter::xml::NetworkXmlWriterContext& context) const {
    const auto& fortescueLine = safeCast<LineFortescue>(extension);

    xml::XmlStreamWriter& writer = context.getWriter();
    writer.writeOptionalAttribute(FORTESCUE_RZ,fortescueLine.getRz());
    writer.writeOptionalAttribute(FORTESCUE_XZ,fortescueLine.getXz());

    const auto& extensionVersion = getExtensionVersionToExport(context);
    if (extensionVersion >= versionOf("1.1")) {
        context.getWriter().writeOptionalAttribute(FORTESCUE_G1Z, fortescueLine.getG1z());
        context.getWriter().writeOptionalAttribute(FORTESCUE_B1Z, fortescueLine.getB1z());
        context.getWriter().writeOptionalAttribute(FORTESCUE_G2Z, fortescueLine.getG2z());
        context.getWriter().writeOptionalAttribute(FORTESCUE_B2Z, fortescueLine.getB2z());
    }

    writer.writeOptionalAttribute(OPEN_PHASE_A, fortescueLine.isOpenPhaseA(), false);
    writer.writeOptionalAttribute(OPEN_PHASE_B, fortescueLine.isOpenPhaseB(), false);
    writer.writeOptionalAttribute(OPEN_PHASE_C, fortescueLine.isOpenPhaseC(), false);
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
