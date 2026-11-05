/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>

#include <powsybl/iidm/AcDcConverter.hpp>
#include <powsybl/iidm/DcLine.hpp>
#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/VoltageSourceConverter.hpp>

#include <powsybl/network/DcDetailedNetworkFactory.hpp>

#include <powsybl/test/AssertionUtils.hpp>

namespace powsybl {

namespace iidm {

BOOST_AUTO_TEST_SUITE(DcConnectableTestSuite)

void assertDcLineConnectionStatus(bool expectedStatus, const DcLine& dcLine) {
    BOOST_CHECK_EQUAL(expectedStatus, dcLine.getDcTerminal1().isConnected());
    BOOST_CHECK_EQUAL(expectedStatus, dcLine.getDcTerminal2().isConnected());
}

void assertAcDcConverterConnectionStatus(bool expectedStatus, const AcDcConverter& converter) {
    BOOST_CHECK_EQUAL(expectedStatus, converter.getDcTerminal1().isConnected());
    BOOST_CHECK_EQUAL(expectedStatus, converter.getDcTerminal2().isConnected());
    //AC side unmodified
    BOOST_CHECK(converter.getTerminal1().isConnected());
}

BOOST_AUTO_TEST_CASE(connectAndDisconnectDcLineTest) {
    Network network = powsybl::network::DcDetailedNetworkFactory::createVscAsymmetricalMonopole();
    DcLine& dcLine = network.getDcLine("dcLinePos");

    //Initially fully connected:
    assertDcLineConnectionStatus(true, dcLine);

    // Disconnect dcLine, which should return true
    BOOST_CHECK(dcLine.disconnectDc());
    assertDcLineConnectionStatus(false, dcLine);

    // Disconnect dcLine again, which should return false since already disconnected
    BOOST_CHECK(!dcLine.disconnectDc());
    assertDcLineConnectionStatus(false, dcLine);

    // Connect dcLine, which should return true
    BOOST_CHECK(dcLine.connectDc());
    assertDcLineConnectionStatus(true, dcLine);

    // Connect dcLine again, which should return false since already connected
    BOOST_CHECK(!dcLine.connectDc());
    assertDcLineConnectionStatus(true, dcLine);

    //Partially disconnect one side:
    BOOST_CHECK(dcLine.getDcTerminal1().disconnect());
    //Succesfully reconnect:
    BOOST_CHECK(dcLine.connectDc());
    assertDcLineConnectionStatus(true, dcLine);

    //Partially disconnect one side:
    BOOST_CHECK(dcLine.getDcTerminal1().disconnect());
    //Succesfully disconnect:
    BOOST_CHECK(dcLine.disconnectDc());
    assertDcLineConnectionStatus(false, dcLine);
}

BOOST_AUTO_TEST_CASE(connectAndDisconnectAcDcConverterTest) {
    Network network = powsybl::network::DcDetailedNetworkFactory::createVscAsymmetricalMonopole();
    VoltageSourceConverter &vsc = network.getVoltageSourceConverter("VscFr");

    // Check vsc is fully connected
    assertAcDcConverterConnectionStatus(true, vsc);

    // Disconnect vsc, which should return true
    BOOST_CHECK(vsc.disconnectDc());
    assertAcDcConverterConnectionStatus(false, vsc);

    // Disconnect vsc again, which should return false since already disconnected
    BOOST_CHECK(!vsc.disconnectDc());
    assertAcDcConverterConnectionStatus(false, vsc);

    // Connect vsc, which should return true
    BOOST_CHECK(vsc.connectDc());
    assertAcDcConverterConnectionStatus(true, vsc);

    // Connect vsc again, which should return false since already connected
    BOOST_CHECK(!vsc.connectDc());
    assertAcDcConverterConnectionStatus(true, vsc);

    // Partially disconnect one DC side :
    BOOST_CHECK(vsc.getDcTerminal1().disconnect());
    //Succesfully reconnect:
    BOOST_CHECK(vsc.connectDc());
    assertAcDcConverterConnectionStatus(true, vsc);

    // Partially disconnect one DC side :
    BOOST_CHECK(vsc.getDcTerminal1().disconnect());
    //Succesfully disconnect:
    BOOST_CHECK(vsc.disconnectDc());
    assertAcDcConverterConnectionStatus(false, vsc);
}



BOOST_AUTO_TEST_SUITE_END()

}  // namespace iidm

}  // namespace powsybl
