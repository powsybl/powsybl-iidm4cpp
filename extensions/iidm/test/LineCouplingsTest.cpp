/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>


#include <powsybl/PowsyblException.hpp>
#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/LineAdder.hpp>
#include <powsybl/iidm/Network.hpp>

#include <powsybl/iidm/extensions/iidm/LineCouplings.hpp>
#include <powsybl/iidm/extensions/iidm/LineCouplingsAdder.hpp>
#include <powsybl/iidm/extensions/iidm/MutualCouplingAdder.hpp>

#include <powsybl/network/EurostagFactory.hpp>

#include <powsybl/test/AssertionUtils.hpp>
#include <powsybl/test/ResourceFixture.hpp>
#include <powsybl/test/converter/RoundTrip.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

BOOST_AUTO_TEST_SUITE(LineCouplingsTestSuite)

BOOST_AUTO_TEST_CASE(LineCouplingsTest) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.setCaseDate(stdcxx::DateTime::parse("2016-12-07T11:18:52.881+01:00"));

    network.newExtension<LineCouplingsAdder>().add();
    POWSYBL_ASSERT_REF_TRUE(network.findExtension<LineCouplings>());

    auto& extension = network.getExtension<LineCouplings>();
    extension.newMutualCoupling()
                .withLine1(network.getLine("NHV1_NHV2_1"))
                .withLine2(network.getLine("NHV1_NHV2_2"))
                .withR(0.5)
                .withX(1.0)
                .add();

    BOOST_CHECK_EQUAL(1, boost::size(extension.getMutualCouplings()));

    auto& mutualCoupling = extension.getMutualCouplings().front();

    BOOST_CHECK_EQUAL("NHV1_NHV2_1", mutualCoupling.getLine1().getId());
    BOOST_CHECK_EQUAL("NHV1_NHV2_2", mutualCoupling.getLine2().getId());
    BOOST_CHECK_EQUAL(0.5, mutualCoupling.getR());
    BOOST_CHECK_EQUAL(1.0, mutualCoupling.getX());
    LineSegment defaultSegmentIsFullSegment;
    BOOST_CHECK(LineSegment::FULL_LINE()==defaultSegmentIsFullSegment);
    BOOST_CHECK(LineSegment::FULL_LINE()==mutualCoupling.getLine1Segment());
    BOOST_CHECK(LineSegment::FULL_LINE()==mutualCoupling.getLine2Segment());
}

BOOST_AUTO_TEST_CASE(testSameLine) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    Line& line = network.getLine("NHV1_NHV2_1");
    MutualCouplingAdder adder = network.getExtension<LineCouplings>()
            .newMutualCoupling()
            .withLine1(line)
            .withLine2(line)
            .withR(0.1)
            .withX(0.2);

    POWSYBL_ASSERT_THROW(adder.add(), PowsyblException, "Lines must be different.");
}

BOOST_AUTO_TEST_CASE(testNullLine) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    Line& line = network.getLine("NHV1_NHV2_1");
    MutualCouplingAdder adder1 = network.getExtension<LineCouplings>()
            .newMutualCoupling()
            .withLine1(line)
            .withR(0.1)
            .withX(0.2);
    POWSYBL_ASSERT_THROW(adder1.add(), PowsyblException, "Lines must be defined.");

    MutualCouplingAdder adder2 = network.getExtension<LineCouplings>()
            .newMutualCoupling()
            .withLine2(line)
            .withR(0.1)
            .withX(0.2);
    POWSYBL_ASSERT_THROW(adder2.add(), PowsyblException, "Lines must be defined.");
}

BOOST_AUTO_TEST_CASE(testDuplicateCoupling) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    auto& lc = network.getExtension<LineCouplings>();

    lc.newMutualCoupling()
            .withLine1(network.getLine("NHV1_NHV2_1"))
            .withLine2(network.getLine("NHV1_NHV2_2"))
            .withR(0.1)
            .withX(0.2)
            .add();

    MutualCouplingAdder adder = lc.newMutualCoupling()
            .withLine1(network.getLine("NHV1_NHV2_2"))
            .withLine2(network.getLine("NHV1_NHV2_1"))
            .withR(0.3)
            .withX(0.4);

    POWSYBL_ASSERT_THROW(adder.add(), PowsyblException, "Mutual coupling already exists between lines 'NHV1_NHV2_2' and 'NHV1_NHV2_1'");
}

BOOST_AUTO_TEST_CASE(testFindSymmetric) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    auto& lc = network.getExtension<LineCouplings>();

    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");

    lc.newMutualCoupling()
            .withLine1(l1)
            .withLine2(l2)
            .withR(0.1)
            .withX(0.2)
            .add();

    POWSYBL_ASSERT_REF_TRUE(lc.findMutualCoupling(l1, l2));
    POWSYBL_ASSERT_REF_TRUE(lc.findMutualCoupling(l2, l1));
}

BOOST_AUTO_TEST_CASE(testRemoveByLines) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    auto& lc = network.getExtension<LineCouplings>();

    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");

    lc.newMutualCoupling()
            .withLine1(l1)
            .withLine2(l2)
            .withR(0.1)
            .withX(0.2)
            .add();

    // Test with mutual coupling that does not exist
    POWSYBL_ASSERT_REF_FALSE(lc.findMutualCoupling(l1, l1));
    BOOST_CHECK(!lc.removeMutualCoupling(l1, l1));
    BOOST_CHECK_EQUAL(1, boost::size(lc.getMutualCouplings()));

    BOOST_CHECK(lc.removeMutualCoupling(l2, l1));

    BOOST_CHECK_EQUAL(0, boost::size(lc.getMutualCouplings()));
    POWSYBL_ASSERT_REF_FALSE(lc.findMutualCoupling(l1, l2));
    POWSYBL_ASSERT_THROW(lc.getMutualCoupling(l1, l2), PowsyblException, "No mutual coupling found between lines 'NHV1_NHV2_1' and 'NHV1_NHV2_2'");

}

BOOST_AUTO_TEST_CASE(testRemoveByMutualCoupling) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    auto& lc = network.getExtension<LineCouplings>();

    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");

    lc.newMutualCoupling()
            .withLine1(l1)
            .withLine2(l2)
            .withR(0.1)
            .withX(0.2)
            .add();

    BOOST_CHECK(lc.removeMutualCoupling(lc.getMutualCouplings().front()));

    BOOST_CHECK_EQUAL(0, boost::size(lc.getMutualCouplings()));
    POWSYBL_ASSERT_REF_FALSE(lc.findMutualCoupling(l1, l2));
}

BOOST_AUTO_TEST_CASE(testSetters) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();

    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");

    MutualCoupling& mc = network.getExtension<LineCouplings>()
            .newMutualCoupling()
            .withLine1(l1)
            .withLine2(l2)
            .withR(0.1)
            .withX(0.2)
            .add();

    BOOST_CHECK_CLOSE(0.1, mc.getR(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(0.2, mc.getX(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK(LineSegment::FULL_LINE()==mc.getLine1Segment());
    BOOST_CHECK(LineSegment::FULL_LINE()==mc.getLine2Segment());

    mc.setR(0.5);
    mc.setX(1.2);
    mc.setLine1Segment(LineSegment{0.2, 0.8});
    mc.setLine2Segment(LineSegment(0.1, 0.9));
    LineSegment ls = LineSegment{0.1, 0.9};

    BOOST_CHECK_CLOSE(0.5, mc.getR(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(1.2, mc.getX(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK(LineSegment(0.2, 0.8)==mc.getLine1Segment());
    BOOST_CHECK(ls==mc.getLine2Segment());

}

BOOST_AUTO_TEST_CASE(testInvalidLineSegment) {

    POWSYBL_ASSERT_THROW(LineSegment(0.6, 0.4), PowsyblException, "Invalid line segment : start: 0.6, end: 0.4.");

    POWSYBL_ASSERT_THROW(LineSegment(-0.5, 0.4), PowsyblException, "Invalid line segment : start: -0.5, end: 0.4.");
    POWSYBL_ASSERT_THROW(LineSegment(0.1, 1.1), PowsyblException, "Invalid line segment : start: 0.1, end: 1.1.");
}

BOOST_AUTO_TEST_CASE(testInvalidRAndX) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();
    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");
    auto& lc = network.getExtension<LineCouplings>();

    // R is NaN
    MutualCouplingAdder& mutualCouplingAdder = lc.newMutualCoupling().withLine1(l1).withLine2(l2);
    POWSYBL_ASSERT_THROW(mutualCouplingAdder.add(), PowsyblException, "r must be defined.");

    // X is NaN
    mutualCouplingAdder.withR(0.1);
    POWSYBL_ASSERT_THROW(mutualCouplingAdder.add(), PowsyblException, "x must be defined.");
}

BOOST_AUTO_TEST_CASE(testReferrerLine) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.newExtension<LineCouplingsAdder>().add();
    Line& l1 = network.getLine("NHV1_NHV2_1");
    Line& l2 = network.getLine("NHV1_NHV2_2");
    Line& l1Copy = network.newLine(l1)
                .setId("NHV1_NHV2_1_COPY")
                .setBus1("NHV1")
                .setConnectableBus1("NHV1")
                .setBus2("NHV2")
                .setConnectableBus2("NHV2")
                .add();
    Line& l2Copy = network.newLine(l2)
                .setId("NHV1_NHV2_2_COPY")
                .setBus1("NHV1")
                .setConnectableBus1("NHV1")
                .setBus2("NHV2")
                .setConnectableBus2("NHV2")
                .add();

    auto& lc = network.getExtension<LineCouplings>();
    lc.newMutualCoupling()
                .withLine1(l1)
                .withLine2(l2)
                .withR(0.1)
                .withX(0.2)
                .add();
    lc.newMutualCoupling()
                .withLine1(l1Copy)
                .withLine2(l2)
                .withR(0.1)
                .withX(0.2)
                .add();
    lc.newMutualCoupling()
                .withLine1(l1)
                .withLine2(l2Copy)
                .withR(0.1)
                .withX(0.2)
                .add();
    lc.newMutualCoupling()
                .withLine1(l2)
                .withLine2(l2Copy)
                .withR(0.1)
                .withX(0.2)
                .add();

    BOOST_CHECK_EQUAL(4, boost::size(lc.getMutualCouplings()));
    //each line only referenced once :
    BOOST_CHECK_EQUAL(1, boost::size(l1.getReferrers()));
    BOOST_CHECK_EQUAL(1, boost::size(l2.getReferrers()));
    BOOST_CHECK_EQUAL(1, boost::size(l1Copy.getReferrers()));
    BOOST_CHECK_EQUAL(1, boost::size(l2Copy.getReferrers()));


    l1Copy.remove();
    //only the mutual coupling referencing l1Copy is removed :
    BOOST_CHECK_EQUAL(3, boost::size(lc.getMutualCouplings()));
    //l2 still referenced by this extension since it's still used for other couplings:
    BOOST_CHECK(l2.isReferenced());

    l2Copy.remove();
    //2 mutual coupling are removed :
    BOOST_CHECK_EQUAL(1, boost::size(lc.getMutualCouplings()));
    BOOST_CHECK(l1.isReferenced());
    BOOST_CHECK(l2.isReferenced());

    //removing the extension, unregister referenced lines:
    network.removeExtension<LineCouplings>();
    BOOST_CHECK(!l1.isReferenced());
    BOOST_CHECK(!l2.isReferenced());
}


BOOST_FIXTURE_TEST_CASE(LineCouplingsSerializerTest, test::ResourceFixture) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.setCaseDate(stdcxx::DateTime::parse("2016-12-07T11:18:52.881+01:00"));
    network.newExtension<LineCouplingsAdder>().add();
    network.getExtension<LineCouplings>()
                .newMutualCoupling()
                .withLine1(network.getLine("NHV1_NHV2_1"))
                .withLine2(network.getLine("NHV1_NHV2_2"))
                .withR(0.5)
                .withX(1.0)
                .add();

    const std::string& networkStr = ResourceFixture::getResource("/lineCouplingsRef_V1_0.xml");
    Network network2 = test::converter::RoundTrip::runXml(network, networkStr);

    auto& mutualCouplings = network2.getExtension<LineCouplings>();
    BOOST_CHECK_EQUAL(1, boost::size(mutualCouplings.getMutualCouplings()));
    auto& mutualCoupling = mutualCouplings.getMutualCouplings().front();
    BOOST_CHECK_EQUAL("NHV1_NHV2_1", mutualCoupling.getLine1().getId());
    BOOST_CHECK_EQUAL("NHV1_NHV2_2", mutualCoupling.getLine2().getId());
    BOOST_CHECK_CLOSE(0.5, mutualCoupling.getR(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(1, mutualCoupling.getX(), std::numeric_limits<double>::epsilon());

    BOOST_CHECK(LineSegment::FULL_LINE()==mutualCoupling.getLine1Segment());
    BOOST_CHECK(LineSegment::FULL_LINE()==mutualCoupling.getLine2Segment());
}

BOOST_FIXTURE_TEST_CASE(LineCouplingsWithSegmentsSerializerTest, test::ResourceFixture) {
    Network network = powsybl::network::EurostagFactory::createTutorial1Network();
    network.setCaseDate(stdcxx::DateTime::parse("2016-12-07T11:18:52.881+01:00"));
    network.newExtension<LineCouplingsAdder>().add();
    network.getExtension<LineCouplings>()
                .newMutualCoupling()
                .withLine1(network.getLine("NHV1_NHV2_1"))
                .withLine2(network.getLine("NHV1_NHV2_2"))
                .withR(0.5)
                .withX(1.0)
                .withLine1Segment(LineSegment(0.4, 0.8))
                .withLine2Segment(LineSegment(0.2, 0.6))
                .add();

    const std::string& networkStr = ResourceFixture::getResource("/lineCouplingsRef_V1_0_withLineSegments.xml");
    Network network2 = test::converter::RoundTrip::runXml(network, networkStr);

    auto& mutualCouplings = network2.getExtension<LineCouplings>();
    BOOST_CHECK_EQUAL(1, boost::size(mutualCouplings.getMutualCouplings()));
    auto& mutualCoupling = mutualCouplings.getMutualCouplings().front();
    BOOST_CHECK_EQUAL("NHV1_NHV2_1", mutualCoupling.getLine1().getId());
    BOOST_CHECK_EQUAL("NHV1_NHV2_2", mutualCoupling.getLine2().getId());
    BOOST_CHECK_CLOSE(0.5, mutualCoupling.getR(), std::numeric_limits<double>::epsilon());
    BOOST_CHECK_CLOSE(1, mutualCoupling.getX(), std::numeric_limits<double>::epsilon());

    BOOST_CHECK(LineSegment(0.4, 0.8)==mutualCoupling.getLine1Segment());
    BOOST_CHECK(LineSegment(0.2, 0.6)==mutualCoupling.getLine2Segment());
}


BOOST_AUTO_TEST_SUITE_END()

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
