/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSXMLSERIALIZER_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSXMLSERIALIZER_HPP

#include <powsybl/iidm/converter/xml/AbstractVersionableExtensionXmlSerializer.hpp>

#include <powsybl/iidm/extensions/iidm/LineSegment.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class LineCouplingsXmlSerializer : public converter::xml::AbstractVersionableExtensionXmlSerializer {

public: // ExtensionXmlSerializer
    bool isSerializable(const Extension& extension) const override;

    Extension& read(Extendable& extendable, converter::xml::NetworkXmlReaderContext& context) const override;

    void write(const Extension& extension, converter::xml::NetworkXmlWriterContext& context) const override;


    LineCouplingsXmlSerializer();
    ~LineCouplingsXmlSerializer() noexcept override = default;

private:
    static LineSegment readSegment(converter::xml::NetworkXmlReaderContext& context, const std::string& startAttributeName, const std::string& endAttributeName);
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSXMLSERIALIZER_HPP

