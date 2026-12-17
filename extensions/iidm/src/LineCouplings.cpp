/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#include <powsybl/iidm/extensions/iidm/LineCouplings.hpp>

#include <boost/range/adaptor/indirected.hpp>

#include <powsybl/iidm/Network.hpp>
#include <powsybl/iidm/extensions/iidm/MutualCouplingAdder.hpp>

namespace powsybl {

namespace iidm {

namespace extensions {

namespace iidm {

LineCouplings::LineCouplings(Network& network) :
    Extension(network) {
        
}

const std::string& LineCouplings::getName() const {
    static std::string s_name = "lineCouplings";
    return s_name;
}

const std::type_index& LineCouplings::getType() const {
    static std::type_index s_type = typeid(LineCouplings);
    return s_type;
}

void LineCouplings::assertExtendable(const stdcxx::Reference<Extendable>& extendable) const {
    if (extendable && !stdcxx::isInstanceOf<Network>(extendable.get())) {
        throw AssertionError(stdcxx::format("Unexpected extendable type: %1% (%2% expected)", stdcxx::demangle(extendable.get()), stdcxx::demangle<Network>()));
    }
}

bool LineCouplings::findCoupling(const Line& line) const {
    for (const auto& coupling : m_mutualCouplings) {
        if(!static_cast<bool>(coupling)) {
            continue;
        }
        if(stdcxx::areSame(coupling->getLine1(), line) || stdcxx::areSame(coupling->getLine2(), line)) {
            return true;
        }
    }
    return false;
}

bool LineCouplings::matches(const MutualCoupling& mutualCoupling, const Line& line1, const Line& line2) {
    return ( (stdcxx::areSame(mutualCoupling.getLine1(), line1) && stdcxx::areSame(mutualCoupling.getLine2(), line2)) ||
             (stdcxx::areSame(mutualCoupling.getLine2(), line1) && stdcxx::areSame(mutualCoupling.getLine1(), line2)) );
}


void LineCouplings::cleanup() {
    //before deleting this extension, unregister from all Lines
    for (auto& coupling : m_mutualCouplings) {
        if(static_cast<bool>(coupling) ) {
            coupling->getLine1().unregisterReferrer(*this);
            coupling->getLine2().unregisterReferrer(*this);
        }
    }
}

void LineCouplings::onReferencedRemoval(Line& removedReference) {
    // Called on deletion of the Line this extension references, look up the couplings and delete those referencing the given line

    std::vector<stdcxx::Reference<Line>> otherLinesFromRemovedCouplings;
    for (const auto& coupling : m_mutualCouplings) {
        if(!coupling) {
            continue;
        }
        if(stdcxx::areSame(removedReference, coupling->getLine1())) {
            otherLinesFromRemovedCouplings.emplace_back(stdcxx::ref(coupling->getLine2()));
        } else if(stdcxx::areSame(removedReference, coupling->getLine2())) {
            otherLinesFromRemovedCouplings.emplace_back(stdcxx::ref(coupling->getLine1()));
        }
    }

    //Delete mutual couplings referencing this Line 
    m_mutualCouplings.erase(std::remove_if(m_mutualCouplings.begin(), m_mutualCouplings.end(), 
            [&removedReference](const std::unique_ptr<MutualCoupling>& mutualCouplingPtr) {
            return (static_cast<bool>(mutualCouplingPtr) && 
                    (stdcxx::areSame(removedReference, mutualCouplingPtr->getLine1()) || stdcxx::areSame(removedReference, mutualCouplingPtr->getLine2())));
            }),
            m_mutualCouplings.end());

    //Check that other Lines that were referenced by the deleted couplings are still referenced by other couplings or not. In the later case we unregister them.
    for (auto& line : otherLinesFromRemovedCouplings) {
        if(!findCoupling(line.get())) {
            line.get().unregisterReferrer(*this);
        }
    }

}
void LineCouplings::onReferencedReplacement(Line& oldReference, Line& /*newReference*/) {
    //We do not manage replacement of Lines : if a Line is replaced (prior its deletion) and this function is invoked, we remove any coupling referencing it:
    onReferencedRemoval(oldReference);
}

stdcxx::const_range<MutualCoupling> LineCouplings::getMutualCouplings() const {
    return m_mutualCouplings | boost::adaptors::indirected;
}

LineCouplings& LineCouplings::add(std::unique_ptr<MutualCoupling>&& mutualCoupling) {
    if(!static_cast<bool>(mutualCoupling)) {
        throw PowsyblException("Cannot add a null mutual coupling");
    }

    //Prevent adding duplicate or symetrical mutual coupling:
    Line& line1 = mutualCoupling->getLine1();
    Line& line2 = mutualCoupling->getLine2();
    stdcxx::Reference<MutualCoupling> duplicate = findMutualCoupling(line1, line2);
    if(static_cast<bool>(duplicate)) {
        throw PowsyblException(stdcxx::format("Mutual coupling already exists between lines '%1%' and '%2%'", line1.getId(), line2.getId()));
    }

    // If given line is not already referenced by this extension, by another coupling, register it.
    // This ensure we register a Line with this Extension only once, even if several couplings references a common Line.
    // Only one of the two lines could be already present since otherwise it would mean we have a duplicate or symetrical
    if(!findCoupling(line1)) {
        line1.registerReferrer(*this);
    }
    if(!findCoupling(line2)) {
        line2.registerReferrer(*this);
    }

    m_mutualCouplings.emplace_back(std::move(mutualCoupling));
    return *this;
}

MutualCouplingAdder LineCouplings::newMutualCoupling() {
    return MutualCouplingAdder(*this);
}

stdcxx::CReference<MutualCoupling> LineCouplings::findMutualCoupling(const Line& line1, const Line& line2) const {
    auto it = std::find_if(m_mutualCouplings.begin(), m_mutualCouplings.end(), [&line1, &line2](const std::unique_ptr<MutualCoupling>& mc) {
        return (static_cast<bool>(mc) && matches(*mc, line1, line2));
    });
    return it != m_mutualCouplings.end() ? stdcxx::cref(*it) : stdcxx::cref<MutualCoupling>();
}

stdcxx::Reference<MutualCoupling> LineCouplings::findMutualCoupling(const Line& line1, const Line& line2) {
    return stdcxx::ref(const_cast<const LineCouplings*>(this)->findMutualCoupling(line1, line2));
}

MutualCoupling& LineCouplings::getMutualCoupling(const Line& line1, const Line& line2) {
    stdcxx::Reference<MutualCoupling> mc = findMutualCoupling(line1, line2);
    if(static_cast<bool>(mc)) {
        return mc.get();
    }
    throw PowsyblException(stdcxx::format("No mutual coupling found between lines '%1%' and '%2%'", line1.getId(), line2.getId()));
}

bool LineCouplings::removeMutualCoupling(const MutualCoupling& mutualCoupling) {
    return removeMutualCoupling(mutualCoupling.getLine1(), mutualCoupling.getLine2());
}

bool LineCouplings::removeMutualCoupling(const Line& line1, const Line& line2) {
    auto it = std::find_if(m_mutualCouplings.begin(), m_mutualCouplings.end(), [&line1, &line2](const std::unique_ptr<MutualCoupling>& mc) {
        return (static_cast<bool>(mc) && matches(*mc, line1, line2));
    });

    if(it != m_mutualCouplings.end()) {
        Line& refLine1 = it->get()->getLine1();
        Line& refLine2 = it->get()->getLine2();
        m_mutualCouplings.erase(it);

        //Check if Lines are still referenced by other couplings or not. In the later case we unregister them.
        if(!findCoupling(refLine1)) {
            refLine1.unregisterReferrer(*this);
        }
        if(!findCoupling(refLine2)) {
            refLine2.unregisterReferrer(*this);
        }
        return true;
    }
    return false;
}

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl
