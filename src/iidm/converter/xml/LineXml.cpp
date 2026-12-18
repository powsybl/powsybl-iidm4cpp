/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include "LineXml.hpp"

#include <powsybl/iidm/ActivePowerLimitsAdder.hpp>
#include <powsybl/iidm/ApparentPowerLimitsAdder.hpp>
#include <powsybl/iidm/CurrentLimitsAdder.hpp>

namespace powsybl {

namespace iidm {

namespace converter {

namespace xml {

LineAdder LineXml::createAdder(Network& network) const {
    return network.newLine();
}

const LineXml& LineXml::getInstance() {
    static LineXml s_instance;
    return s_instance;
}

const char* LineXml::getRootElementName() const {
    return LINE;
}

Line& LineXml::readRootElementAttributes(LineAdder& adder, Network& /*network*/, NetworkXmlReaderContext& context) const {
    const auto& r = context.getReader().getAttributeValue<double>(R);
    const auto& x = context.getReader().getAttributeValue<double>(X);
    const auto& g1 = IidmXmlUtil::readFormerlyMandatoryDoubleAttribute(context, G1, IidmXmlVersion::V1_17());
    const auto& b1 = IidmXmlUtil::readFormerlyMandatoryDoubleAttribute(context, B1, IidmXmlVersion::V1_17());
    const auto& g2 = IidmXmlUtil::readFormerlyMandatoryDoubleAttribute(context, G2, IidmXmlVersion::V1_17());
    const auto& b2 = IidmXmlUtil::readFormerlyMandatoryDoubleAttribute(context, B2, IidmXmlVersion::V1_17());
    adder.setR(r)
        .setX(x)
        .setG1(g1)
        .setB1(b1)
        .setG2(g2)
        .setB2(b2);
    readNodeOrBus(adder, context);
    Line& line = adder.add();
    readPQ(line.getTerminal1(), context.getReader(), 1);
    readPQ(line.getTerminal2(), context.getReader(), 2);

    IidmXmlUtil::runInBetweenVersions(IidmXmlVersion::V1_12(), IidmXmlVersion::V1_15(),  context.getVersion(), [&context, &line](){
        readSelectedGroupId(context, line.getId(), [&line](const std::string& selectedId) {
            line.setSelectedOperationalLimitsGroup1(selectedId);
        }, 1);
        readSelectedGroupId(context, line.getId(), [&line](const std::string& selectedId) {
            line.setSelectedOperationalLimitsGroup2(selectedId);
        }, 2);
    });
    IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_16(),  context.getVersion(), [&context, &line](){
        readAllSelectedGroupIds(context, line.getId(), [&line](const std::list<std::string>& selectedIds) {
            line.addSelectedOperationalLimitsGroups1(selectedIds);
        }, 1);
        readAllSelectedGroupIds(context, line.getId(), [&line](const std::list<std::string>& selectedIds) {
            line.addSelectedOperationalLimitsGroups2(selectedIds);
        }, 2);
    });

    return line;
}

void LineXml::readSubElements(Line& line, NetworkXmlReaderContext& context) const {
    context.getReader().readUntilEndElement(LINE, [this, &line, &context]() {
        if (context.getReader().getLocalName() == LIMITS_GROUP_1) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), LIMITS_GROUP_1, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_12(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_12(), context.getVersion(), [&context, &line]() {
                readLoadingLimitsGroup(context, line.getId(), ThreeSides::ONE, LIMITS_GROUP_1, [&line](const std::string& id){
                    return stdcxx::ref(line.newOperationalLimitsGroup1(id));
                });
            });
        } else if (context.getReader().getLocalName() == ACTIVE_POWER_LIMITS_1) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), ACTIVE_POWER_LIMITS_1, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_5(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_5(), context.getVersion(), [&context, &line]() { readActivePowerLimits(line.getOrCreateSelectedOperationalLimitsGroup1().newActivePowerLimits(), context, 1); });
        } else if (context.getReader().getLocalName() == APPARENT_POWER_LIMITS_1) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), APPARENT_POWER_LIMITS_1, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_5(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_5(), context.getVersion(), [&context, &line]() { readApparentPowerLimits(line.getOrCreateSelectedOperationalLimitsGroup1().newApparentPowerLimits(), context, 1); });
        } else if (context.getReader().getLocalName() == CURRENT_LIMITS1) {
            readCurrentLimits(line.getOrCreateSelectedOperationalLimitsGroup1().newCurrentLimits(), context, 1);
        } else if(context.getReader().getLocalName() == LIMITS_GROUP_2) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), LIMITS_GROUP_2, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_12(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_12(), context.getVersion(), [&context, &line]() {
                readLoadingLimitsGroup(context, line.getId(), ThreeSides::TWO, LIMITS_GROUP_2, [&line](const std::string& id){
                    return stdcxx::ref(line.newOperationalLimitsGroup2(id));
                });
            });
        } else if (context.getReader().getLocalName() == ACTIVE_POWER_LIMITS_2) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), ACTIVE_POWER_LIMITS_2, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_5(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_5(), context.getVersion(), [&context, &line]() { readActivePowerLimits(line.getOrCreateSelectedOperationalLimitsGroup2().newActivePowerLimits(), context, 2); });
        } else if (context.getReader().getLocalName() == APPARENT_POWER_LIMITS_2) {
            IidmXmlUtil::assertMinimumVersion(getRootElementName(), APPARENT_POWER_LIMITS_2, ErrorMessage::NOT_SUPPORTED, IidmXmlVersion::V1_5(), context);
            IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_5(), context.getVersion(), [&context, &line]() { readApparentPowerLimits(line.getOrCreateSelectedOperationalLimitsGroup2().newApparentPowerLimits(), context, 2); });
        } else if (context.getReader().getLocalName() == CURRENT_LIMITS2) {
            readCurrentLimits(line.getOrCreateSelectedOperationalLimitsGroup2().newCurrentLimits(), context, 2);
        } else {
            AbstractSimpleIdentifiableXml::readSubElements(line, context);
        }
    });
}

void LineXml::writeRootElementAttributes(const Line& line, const Network& /*network*/, NetworkXmlWriterContext& context) const {
    context.getWriter().writeAttribute(R, line.getR());
    context.getWriter().writeAttribute(X, line.getX());
    IidmXmlUtil::writeFormerlyMandatoryDoubleAttribute(context, G1, line.getG1(), IidmXmlVersion::V1_17());
    IidmXmlUtil::writeFormerlyMandatoryDoubleAttribute(context, B1, line.getB1(), IidmXmlVersion::V1_17());
    IidmXmlUtil::writeFormerlyMandatoryDoubleAttribute(context, G2, line.getG2(), IidmXmlVersion::V1_17());
    IidmXmlUtil::writeFormerlyMandatoryDoubleAttribute(context, B2, line.getB2(), IidmXmlVersion::V1_17());
    writeNodeOrBus(line.getTerminal1(), context, 1);
    writeNodeOrBus(line.getTerminal2(), context, 2);
    if (context.getOptions().isWithBranchSV()) {
        writePQ(line.getTerminal1(), context.getWriter(), 1);
        writePQ(line.getTerminal2(), context.getWriter(), 2);
    }
    IidmXmlUtil::runInBetweenVersions(IidmXmlVersion::V1_12(), IidmXmlVersion::V1_15(), context.getVersion(),[&line, &context](){
        writeSelectedGroupId(line.getSelectedOperationalLimitsGroupId1(), context, 1);
        writeSelectedGroupId(line.getSelectedOperationalLimitsGroupId2(), context, 2);
    });
    IidmXmlUtil::runFromMinimumVersion(IidmXmlVersion::V1_16(), context.getVersion(),[&line, &context](){
        writeAllSelectedGroupIds(line.getAllSelectedOperationalLimitsGroupIds1(), context, 1);
        writeAllSelectedGroupIds(line.getAllSelectedOperationalLimitsGroupIds2(), context, 2);
    });
}

void LineXml::writeSubElements(const Line& line, const Network& /*network*/, NetworkXmlWriterContext& context) const {

    if(context.getOptions().isOnlySelectedOperationalLimitsGroups()) {
        writeLimits(context, getRootElementName(), line.getSelectedOperationalLimitsGroup1(), line.getAllSelectedOperationalLimitsGroups1(), 1);
        writeLimits(context, getRootElementName(), line.getSelectedOperationalLimitsGroup2(), line.getAllSelectedOperationalLimitsGroups2(), 2);
    } else {
        writeLimits(context, getRootElementName(), line.getSelectedOperationalLimitsGroup1(), line.getOperationalLimitsGroups1(), 1);
        writeLimits(context, getRootElementName(), line.getSelectedOperationalLimitsGroup2(), line.getOperationalLimitsGroups2(), 2);
    }

}

}  // namespace xml

}  // namespace converter

}  // namespace iidm

}  // namespace powsybl

