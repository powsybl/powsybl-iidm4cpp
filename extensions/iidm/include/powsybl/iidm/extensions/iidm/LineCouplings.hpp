/**
 * Copyright (c) 2026, RTE (http://www.rte-france.com)
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */

#ifndef POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGS_HPP
#define POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGS_HPP

#include <powsybl/iidm/Extension.hpp>
#include <powsybl/iidm/Line.hpp>
#include <powsybl/iidm/Referrer.hpp>

#include <powsybl/iidm/extensions/iidm/MutualCoupling.hpp>

#include <powsybl/stdcxx/range.hpp>
#include <powsybl/stdcxx/reference.hpp>

namespace powsybl {

namespace iidm {

class Network;

namespace extensions {

namespace iidm {

class MutualCouplingAdder;

class LineCouplings : public Extension, public Referrer<Line> {
public:
    // Extension
    const std::string& getName() const override;

    const std::type_index& getType() const override;

    /**
     * Unregister this extension from all referrers before deletion of this extension
     */
    void cleanup() override;

    //Referrer<Line>
    /**
     * called by ReferrerManager just before the given Line's deletion.
     * Ensure we remove any coupling referencing this Line.
     */
    void onReferencedRemoval(Line& removedReference) override;
    //Referrer<Line>
    /**
     * called by ReferrerManager just before the given Line's replacement (and deletion).
     * We do not manage mutual couplings' Lnie replacement.
     * We remove any coupling referencing the removed Line.
     */ 
    void onReferencedReplacement(Line& oldReference, Line& newReference) override;

    ~LineCouplings() noexcept override = default;

    /**
     * Gets all mutual couplings in the network.
     */
    stdcxx::const_range<MutualCoupling> getMutualCouplings() const;

    /**
     * Adds a mutual coupling.
     * @param mutualCoupling the mutual coupling to add
     * @return the current line couplings extension
     * @throws PowsyblException if the coupling is invalid or already exists
     */
    LineCouplings& add(std::unique_ptr<MutualCoupling>&& mutualCoupling);

    /**
     * Creates a new mutual coupling adder.
     * @return a mutual coupling adder
     */
    MutualCouplingAdder newMutualCoupling();

    /**
     * Finds a mutual coupling between two lines.
     * The order of the lines does not matter.
     * @param line1 the first line
     * @param line2 the second line
     * @return the mutual coupling if found, or empty if not
     */
    stdcxx::CReference<MutualCoupling> findMutualCoupling(const Line& line1, const Line& line2) const;
    stdcxx::Reference<MutualCoupling> findMutualCoupling(const Line& line1, const Line& line2);

    /**
     * Gets a mutual coupling between two lines,
     * @throws PowsyblException if no mutual coupling found
     */
    MutualCoupling& getMutualCoupling(const Line& line1, const Line& line2);

    /**
     * Removes a mutual coupling.
     * @param mutualCoupling the mutual coupling to remove
     * @return true if the mutual coupling was removed, false otherwise
     */
    bool removeMutualCoupling(const MutualCoupling& mutualCoupling);

    /**
     * Removes a mutual coupling between two lines.
     * @param line1 the first line
     * @param line2 the second line
     * @return true if the mutual coupling was removed, false otherwise
     */
    bool removeMutualCoupling(const Line& line1, const Line& line2);



protected:  // Extension
    void assertExtendable(const stdcxx::Reference<Extendable>& extendable) const override;

private:
    explicit LineCouplings(Network& network);
    friend class LineCouplingsAdder;

    /**
     * Returns true if any of the mutual coupling match the given line
     */
    bool findCoupling(const Line& line) const;

    /**
     * Returns true if the given mutual coupling matches the two given lines (whatever the order of the lines)
     */
    static bool matches(const MutualCoupling& mutualCoupling, const Line& line1, const Line& line2);

    //Referrer<Line> inheritance used to delete Coupling if associated Line is removed from Network
    std::list<std::unique_ptr<MutualCoupling>> m_mutualCouplings;

};

}  // namespace iidm

}  // namespace extensions

}  // namespace iidm

}  // namespace powsybl

#endif  // POWSYBL_IIDM_EXTENSIONS_IIDM_LINECOUPLINGS_HPP
