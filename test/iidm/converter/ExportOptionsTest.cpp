/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <boost/test/unit_test.hpp>

#include <powsybl/iidm/Enum.hpp>
#include <powsybl/iidm/converter/ExportOptions.hpp>

#include <powsybl/test/AssertionUtils.hpp>

namespace powsybl {

namespace iidm {

namespace converter {

BOOST_AUTO_TEST_SUITE(ExportOptionsTestSuite)

BOOST_AUTO_TEST_CASE(defaultConstructor) {
    ExportOptions options;

    BOOST_CHECK(!options.isAnonymized());
    options.setAnonymized(true);
    BOOST_CHECK(options.isAnonymized());

    BOOST_CHECK(options.isIndent());
    options.setIndent(false);
    BOOST_CHECK(!options.isIndent());

    BOOST_CHECK(!options.isOnlyMainCc());
    options.setOnlyMainCc(true);
    BOOST_CHECK(options.isOnlyMainCc());

    BOOST_CHECK(!options.isThrowExceptionIfExtensionNotFound());
    options.setThrowExceptionIfExtensionNotFound(true);
    BOOST_CHECK(options.isThrowExceptionIfExtensionNotFound());

    BOOST_CHECK_EQUAL(static_cast<int>(TopologyLevel::NODE_BREAKER), static_cast<int>(options.getTopologyLevel()));
    options.setTopologyLevel(TopologyLevel::BUS_BREAKER);
    BOOST_CHECK_EQUAL(static_cast<int>(TopologyLevel::BUS_BREAKER), static_cast<int>(options.getTopologyLevel()));

    BOOST_CHECK(options.isWithBranchSV());
    options.setWithBranchSV(false);
    BOOST_CHECK(!options.isWithBranchSV());

    BOOST_TEST("", options.getVersion());
    options.setVersion("V1.0");
    BOOST_TEST("V1.0", options.getVersion());

    BOOST_CHECK(options.isWithAutomationSystems());
    options.setWithAutomationSystems(false);
    BOOST_CHECK(!options.isWithAutomationSystems());

    BOOST_CHECK(options.withExtension("abc"));
    BOOST_CHECK(options.withExtension("def"));

    BOOST_CHECK_EQUAL(ExportOptions::BusBranchVoltageLevelIncompatibilityBehavior::THROW_EXCEPTION, options.getBusBranchVoltageLevelIncompatibilityBehavior());

    BOOST_CHECK(!options.isFlatten());
    options.setFlatten(true);
    BOOST_CHECK(options.isFlatten());

    BOOST_CHECK(!options.isForceExportNetworkWithBetaFeatures());
    options.setForceExportNetworkWithBetaFeatures(true);
    BOOST_CHECK(options.isForceExportNetworkWithBetaFeatures());

    BOOST_CHECK(!options.isOnlySelectedOperationalLimitsGroups());
    options.setOnlySelectedOperationalLimitsGroups(true);
    BOOST_CHECK(options.isForceExportNetworkWithBetaFeatures());

}

BOOST_AUTO_TEST_CASE(constructor) {
    ExportOptions options(true,  // withBranchSV
                          false,  // indent
                          true,  // onlyMainCc
                          TopologyLevel::BUS_BREAKER,  // topologyLevel
                          true,  // throwExceptionIfExtensionNotFound
                          "V1.0",
                          ExportOptions::IidmVersionIncompatibilityBehavior::THROW_EXCEPTION,
                          true);

    BOOST_CHECK(!options.isIndent());
    BOOST_CHECK(options.isOnlyMainCc());
    BOOST_CHECK(options.isThrowExceptionIfExtensionNotFound());
    BOOST_CHECK_EQUAL(static_cast<int>(TopologyLevel::BUS_BREAKER), static_cast<int>(options.getTopologyLevel()));
    BOOST_CHECK(options.isWithBranchSV());
    BOOST_TEST("V1.0", options.getVersion());
    BOOST_CHECK_EQUAL(ExportOptions::IidmVersionIncompatibilityBehavior::THROW_EXCEPTION, options.getIidmVersionIncompatibilityBehavior());
    BOOST_CHECK(options.isWithAutomationSystems());
    BOOST_CHECK(options.isFlatten());
    BOOST_CHECK(!options.isForceExportNetworkWithBetaFeatures());
    BOOST_CHECK(!options.isOnlySelectedOperationalLimitsGroups());
}

BOOST_AUTO_TEST_CASE(initFromProperties) {
    stdcxx::Properties properties;
    properties.set(ExportOptions::ANONYMISED, "true");
    properties.set(ExportOptions::INDENT, "false");
    properties.set(ExportOptions::ONLY_MAIN_CC, "false");
    properties.set(ExportOptions::THROW_EXCEPTION_IF_EXTENSION_NOT_FOUND, "true");
    properties.set(ExportOptions::TOPOLOGY_LEVEL, "NODE_BREAKER");
    properties.set(ExportOptions::WITH_BRANCH_STATE_VARIABLES, "true");
    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "");
    properties.set(ExportOptions::VERSION, "1.0");
    properties.set(ExportOptions::IIDM_VERSION_INCOMPATIBILITY_BEHAVIOR, "LOG_ERROR");
    properties.set(ExportOptions::WITH_AUTOMATION_SYSTEMS, "false");
    properties.set(ExportOptions::BUS_BRANCH_VOLTAGE_LEVEL_INCOMPATIBILITY_BEHAVIOR, "KEEP_ORIGINAL_TOPOLOGY");
    properties.set(ExportOptions::FLATTEN, "true");
    properties.set(ExportOptions::FORCE_EXPORT_NETWORK_WITH_BETA_FEATURES, "true");
    properties.set(ExportOptions::ONLY_SELECTED_OPERATIONAL_LIMITS_GROUPS, "true");

    ExportOptions options(properties);

    BOOST_CHECK(options.isAnonymized());
    BOOST_CHECK(!options.isIndent());
    BOOST_CHECK(!options.isOnlyMainCc());
    BOOST_CHECK(options.isThrowExceptionIfExtensionNotFound());
    BOOST_CHECK_EQUAL(TopologyLevel::NODE_BREAKER, options.getTopologyLevel());
    BOOST_CHECK(options.isWithBranchSV());
    BOOST_CHECK(!options.withExtension("abc"));
    BOOST_CHECK(!options.withExtension("def"));
    BOOST_CHECK_EQUAL("1.0", options.getVersion());
    BOOST_CHECK_EQUAL(ExportOptions::IidmVersionIncompatibilityBehavior::LOG_ERROR, options.getIidmVersionIncompatibilityBehavior());
    BOOST_CHECK(!options.isWithAutomationSystems());
    BOOST_CHECK_EQUAL(ExportOptions::BusBranchVoltageLevelIncompatibilityBehavior::KEEP_ORIGINAL_TOPOLOGY, options.getBusBranchVoltageLevelIncompatibilityBehavior());
    BOOST_CHECK(options.isFlatten());
    BOOST_CHECK(options.isForceExportNetworkWithBetaFeatures());
    BOOST_CHECK(options.isOnlySelectedOperationalLimitsGroups());
}

BOOST_AUTO_TEST_CASE(checkAllExtensions) {
    stdcxx::Properties properties;
    ExportOptions options(properties);
    BOOST_CHECK(options.withExtension("abc"));
    BOOST_CHECK(options.withExtension("def"));

    properties.set(ExportOptions::EXTENSIONS_EXCLUDED_LIST, "");
    ExportOptions options2(properties);
    BOOST_CHECK(options2.withExtension("abc"));
    BOOST_CHECK(options2.withExtension("def"));
}

BOOST_AUTO_TEST_CASE(checkNoExtension) {
    stdcxx::Properties properties;
    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "");

    ExportOptions options(properties);
    BOOST_CHECK(!options.withExtension("abc"));
    BOOST_CHECK(!options.withExtension("def"));
}

BOOST_AUTO_TEST_CASE(checkSomeExtensions) {
    stdcxx::Properties properties;

    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "loadFoo,loadBar");
    ExportOptions options(properties);
    BOOST_CHECK(options.withExtension("loadFoo"));
    BOOST_CHECK(options.withExtension("loadBar"));
    BOOST_CHECK(!options.withExtension("abc"));
    BOOST_CHECK(!options.withExtension("def"));

    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "loadFoo:loadBar");
    ExportOptions options2(properties);
    BOOST_CHECK(options2.withExtension("loadFoo"));
    BOOST_CHECK(options2.withExtension("loadBar"));
    BOOST_CHECK(!options2.withExtension("abc"));
    BOOST_CHECK(!options2.withExtension("def"));

    properties.set(ExportOptions::EXTENSIONS_INCLUDED_LIST, "loadFoo");
    ExportOptions options3(properties);
    BOOST_CHECK(options3.withExtension("loadFoo"));
    BOOST_CHECK(!options3.withExtension("loadBar"));
    BOOST_CHECK(!options3.withExtension("abc"));
    BOOST_CHECK(!options3.withExtension("def"));

    properties.set(ExportOptions::EXTENSIONS_EXCLUDED_LIST, "loadFoo,loadBar");

    POWSYBL_ASSERT_THROW(new ExportOptions(properties), PowsyblException, "You can't define both included and excluded extensions in parameters.");
    properties.remove(ExportOptions::EXTENSIONS_INCLUDED_LIST);
    ExportOptions options4(properties);
    BOOST_CHECK(!options4.withExtension("loadFoo"));
    BOOST_CHECK(!options4.withExtension("loadBar"));
    BOOST_CHECK(options4.withExtension("abc"));
    BOOST_CHECK(options4.withExtension("def"));

    properties.set(ExportOptions::EXTENSIONS_EXCLUDED_LIST, "loadBar");
    ExportOptions options5(properties);
    BOOST_CHECK(options5.withExtension("loadFoo"));
    BOOST_CHECK(!options5.withExtension("loadBar"));
    BOOST_CHECK(options5.withExtension("abc"));
    BOOST_CHECK(options5.withExtension("def"));

}

BOOST_AUTO_TEST_CASE(checkVoltageLevelsTopologyLevel) {
    stdcxx::Properties properties;

    properties.set(ExportOptions::VOLTAGE_LEVELS_NODE_BREAKER, "vl1,vl2");
    properties.set(ExportOptions::VOLTAGE_LEVELS_BUS_BREAKER, "vl3");

    ExportOptions options1(properties);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl1").get(), TopologyLevel::NODE_BREAKER);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl2").get(), TopologyLevel::NODE_BREAKER);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl3").get(), TopologyLevel::BUS_BREAKER);
    BOOST_CHECK(!options1.getVoltageLevelTopologyLevel("undefinedVL").has_value());

    //Can add extra voltageLevel after or modify values:
    options1.addVoltageLevelTopologyLevel("vl1", TopologyLevel::BUS_BRANCH);
    options1.addVoltageLevelTopologyLevel("vl4", TopologyLevel::NODE_BREAKER);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl1").get(), TopologyLevel::BUS_BRANCH);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl2").get(), TopologyLevel::NODE_BREAKER);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl3").get(), TopologyLevel::BUS_BREAKER);
    BOOST_CHECK_EQUAL(options1.getVoltageLevelTopologyLevel("vl4").get(), TopologyLevel::NODE_BREAKER);
    BOOST_CHECK(!options1.getVoltageLevelTopologyLevel("undefinedVL").has_value());

    //if same voltage level with different topology level, ignored
    properties.set(ExportOptions::VOLTAGE_LEVELS_BUS_BRANCH, "vl2,vl4,,vl5");
    ExportOptions options2(properties);
    BOOST_CHECK_EQUAL(options2.getVoltageLevelTopologyLevel("vl1").get(), TopologyLevel::NODE_BREAKER);
    BOOST_CHECK(!options2.getVoltageLevelTopologyLevel("vl2").has_value());
    BOOST_CHECK_EQUAL(options2.getVoltageLevelTopologyLevel("vl3").get(), TopologyLevel::BUS_BREAKER);
    BOOST_CHECK_EQUAL(options2.getVoltageLevelTopologyLevel("vl4").get(), TopologyLevel::BUS_BRANCH);
    BOOST_CHECK_EQUAL(options2.getVoltageLevelTopologyLevel("vl5").get(), TopologyLevel::BUS_BRANCH);
    BOOST_CHECK(!options2.getVoltageLevelTopologyLevel("undefinedVL").has_value());


}


BOOST_AUTO_TEST_SUITE_END()

}  // namespace converter

}  // namespace iidm

}  // namespace powsybl
