/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSADDER_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSADDER_HPP

#include <powsybl/iidm/ExtensionAdder.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

class LineCouplingsAdder : public ExtensionAdder {
public:
    /**
     * Constructor
     */
    explicit LineCouplingsAdder(Extendable& extendable);

    /**
     * Copy constructor
     */
    LineCouplingsAdder(const LineCouplingsAdder&) = default;

    /**
     * Move constructor
     */
    LineCouplingsAdder(LineCouplingsAdder&&) noexcept = default;

    /**
     * Destructor
     */
    ~LineCouplingsAdder() noexcept override = default;

    /**
     * Copy assignment operator
     */
    LineCouplingsAdder& operator=(const LineCouplingsAdder&) = delete;

    /**
     * Move assignment operator
     */
    LineCouplingsAdder& operator=(LineCouplingsAdder&&) = delete;

private:  // ExtensionAdder
    std::unique_ptr<Extension> createExtension(Extendable& extendable) const override;
};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGSADDER_HPP
