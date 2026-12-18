/**
 * Copyright (c) 2021, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/ActivePowerLimitsAdder.hpp>

namespace powsybl {

namespace iidm {

ActivePowerLimitsAdder::ActivePowerLimitsAdder(OperationalLimitsGroup& owner) :
    LoadingLimitsAdder(owner) {
}

ActivePowerLimitsAdder::ActivePowerLimitsAdder(OperationalLimitsGroup& owner, const ActivePowerLimits& limits) :
    LoadingLimitsAdder(owner, limits) {
}

ActivePowerLimits& ActivePowerLimitsAdder::add() {
    Network& network = m_owner.getNetwork();
    network.setValidationLevelIfGreaterThan(checkLoadingLimits());
    auto apl = getDetectionKind() == DetectionKind::HIGH ? 
        std::make_shared<ActivePowerLimits>(m_owner, getPermanentLimit(), getPermanentLimitName(), getTemporaryLimits(), getFictitiousLimits()) :
        std::make_shared<ActivePowerLimits>(m_owner, getTemporaryLimits(), getFictitiousLimits());
    auto limit = m_owner.setOperationalLimits(LimitType::ACTIVE_POWER, apl);
    copyPropertiesTo(limit.get());
    return static_cast<ActivePowerLimits&>(limit.get());
}

}  // namespace iidm

}  // namespace powsybl
