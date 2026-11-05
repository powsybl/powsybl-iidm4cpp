/**
 * Copyright (c) 2019, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/converter/xml/NetworkXmlReaderContext.hpp>

#include <powsybl/iidm/converter/Anonymizer.hpp>
#include <powsybl/xml/XmlStreamReader.hpp>

namespace powsybl {

namespace iidm {

namespace converter {

namespace xml {

NetworkXmlReaderContext::NetworkXmlReaderContext(std::unique_ptr<Anonymizer>&& anonymizer, powsybl::xml::XmlStreamReader& reader, const ImportOptions& options, const IidmXmlVersion& version) :
    m_reader(reader),
    m_anonymizer(std::move(anonymizer)),
    m_options(options),
    m_version(version),
    m_networkValidationLevel(ValidationLevel::STEADY_STATE_HYPOTHESIS) {

}

void NetworkXmlReaderContext::addEndTask(const XmlReaderEndTask::Step& step, const std::function<void()>& endTask) {
    m_endTasks[step].emplace_back(XmlReaderEndTask(step, endTask));
}

void NetworkXmlReaderContext::checkAndAddExtensionNamespaceUri() {
    std::string namespaceUri = m_reader.getNamespace();
    if (!namespaceUri.empty()) {
        m_extensionsNamespaceUri.emplace(std::move(namespaceUri));
    }
}

bool NetworkXmlReaderContext::containsExtensionNamespaceUri(const std::string& extensionNamespaceUri) const {
    return m_extensionsNamespaceUri.find(extensionNamespaceUri) != m_extensionsNamespaceUri.end();
}

const Anonymizer& NetworkXmlReaderContext::getAnonymizer() const {
    return *m_anonymizer;
}

const std::map<XmlReaderEndTask::Step, std::list<XmlReaderEndTask>>& NetworkXmlReaderContext::getEndTasks() const {
    return m_endTasks;
}

void NetworkXmlReaderContext::executeEndTasks(const XmlReaderEndTask::Step& step) {
    //Also tries to run tasks from 'previous' steps. (XmlReaderEndTask can be performed only once)
    for (auto& tasksPerStep : m_endTasks) {
        if(tasksPerStep.first > step) {
           return; 
        }

        for (auto& endTask : tasksPerStep.second) {
            endTask.runTask();
        }
    }
}

const std::string& NetworkXmlReaderContext::getExtensionVersion(const ExtensionXmlSerializer& extensionXmlSerializer) const {
    static std::string s_version;
    for (const std::string& version : extensionXmlSerializer.getVersions()) {
        auto it = m_extensionsNamespaceUri.find(extensionXmlSerializer.getNamespaceUri(version));
        if (it != m_extensionsNamespaceUri.end()) {
            return version;
        }
    }
    return s_version;
}

const ImportOptions& NetworkXmlReaderContext::getOptions() const {
    return m_options;
}

const powsybl::xml::XmlStreamReader& NetworkXmlReaderContext::getReader() const {
    return m_reader;
}

const IidmXmlVersion& NetworkXmlReaderContext::getVersion() const {
    return m_version;
}

NetworkXmlReaderContext& NetworkXmlReaderContext::setNetworkValidationLevel(const ValidationLevel& networkValidationLevel) {
    m_networkValidationLevel = networkValidationLevel;
    return *this;
}

const ValidationLevel& NetworkXmlReaderContext::getNetworkValidationLevel() const {
    return m_networkValidationLevel;
}


void NetworkXmlReaderContext::addIgnoredEquipment(const std::string& equipmentId) {
    m_ignoredEquipments.insert(equipmentId);
}

bool NetworkXmlReaderContext::isIgnoredEquipment(const std::string& equipmentId) const {
    return m_ignoredEquipments.find(equipmentId)!=m_ignoredEquipments.cend();
}

void NetworkXmlReaderContext::addSelectedGroupIds(const std::string& identifiableId, const ThreeSides& side, const std::list<std::string>& selectedGroupdIds) {
    m_selectedOperationalLimitsGroupsByIdSide.emplace(std::make_pair(identifiableId, side), selectedGroupdIds);
}

bool NetworkXmlReaderContext::isSelectedGroupId(const std::string& identifiableId, const ThreeSides& side, const std::string& groupId) const {
    const auto& iteratorIdSideRslt = m_selectedOperationalLimitsGroupsByIdSide.find({identifiableId, side});
    if(iteratorIdSideRslt!=m_selectedOperationalLimitsGroupsByIdSide.cend()) {
        const auto& rslt = std::find(iteratorIdSideRslt->second.cbegin(), iteratorIdSideRslt->second.cend(), groupId);
        return rslt!=iteratorIdSideRslt->second.cend();
    }
    return false;
}

}  // namespace xml

}  // namespace converter

}  // namespace iidm

}  // namespace powsybl
