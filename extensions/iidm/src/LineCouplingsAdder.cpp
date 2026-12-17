/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineCouplingsAdder.hpp>

#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/extensions/iidm/LineCouplings.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineCouplingsAdder::LineCouplingsAdder(Extendable& extendable) :
    ExtensionAdder(extendable) {
}

std::unique_ptr<Extension> LineCouplingsAdder::createExtension(Extendable& extendable) const {
    if (stdcxx::isInstanceOf<Network>(extendable)) {
        return std::unique_ptr<LineCouplings>(new LineCouplings(dynamic_cast<Network&>(extendable)));
    }
    throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable), stdcxx::demangle<Network>()));
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
