/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_OBESRVABILITYAREAXMLSERIALIZER_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_OBESRVABILITYAREAXMLSERIALIZER_HPP

#include <powsybl/iidm/converter/xml/AbstractExtensionXmlSerializer.hpp>

#include <powsybl/iidm/VoltageLevel.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class ObservabilityArea;
class ObservabilityAreaAdder;

class ObservabilityAreaXmlSerializer : public converter::xml::AbstractExtensionXmlSerializer {
public:  // ExtensionXmlSerializer
    bool isSerializable(const Extension& extension) const override;

    Extension& read(Extendable& extendable, converter::xml::NetworkXmlReaderContext& context) const override;

    void write(const Extension& extension, converter::xml::NetworkXmlWriterContext& context) const override;

public:
    ObservabilityAreaXmlSerializer();

    ~ObservabilityAreaXmlSerializer() noexcept override = default;


private:
    void writeInConfiguredTopology(converter::xml::NetworkXmlWriterContext& context, const ObservabilityArea& observabilityArea, const VoltageLevel& voltageLevel) const;

    void writeInCalculatedTopology(converter::xml::NetworkXmlWriterContext& context, const ObservabilityArea& area, const VoltageLevel& voltageLevel) const;

    static void setObservabilityArea(const TopologyKind& topologyKind, ObservabilityAreaAdder& adder, converter::xml::NetworkXmlReaderContext& context);
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_OBESRVABILITYAREAXMLSERIALIZER_HPP
