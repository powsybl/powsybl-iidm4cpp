/**
 * Copyright (c) 2021, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/ApparentPowerLimitsAdder.hpp>

namespace powsybl {

namespace iidm {

ApparentPowerLimitsAdder::ApparentPowerLimitsAdder(OperationalLimitsGroup& owner) :
    LoadingLimitsAdder(owner) {
}

ApparentPowerLimitsAdder::ApparentPowerLimitsAdder(OperationalLimitsGroup& owner, const ApparentPowerLimits& limits) :
    LoadingLimitsAdder(owner, limits) {
}

ApparentPowerLimits& ApparentPowerLimitsAdder::add() {
    Network& network = m_owner.getNetwork();
    network.setValidationLevelIfGreaterThan(checkLoadingLimits());
    auto apl = getDetectionKind() == DetectionKind::HIGH ? 
        std::make_shared<ApparentPowerLimits>(m_owner, getPermanentLimit(), getPermanentLimitName(), getTemporaryLimits(), getFictitiousLimits()) :
        std::make_shared<ApparentPowerLimits>(m_owner, getTemporaryLimits(), getFictitiousLimits());
    auto limit = m_owner.setOperationalLimits(LimitType::APPARENT_POWER, apl);
    copyPropertiesTo(limit.get());
    return static_cast<ApparentPowerLimits&>(limit.get());
}

}  // namespace iidm

}  // namespace powsybl
