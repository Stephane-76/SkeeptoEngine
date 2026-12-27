//=============================================================================
// Collaboration payload limits for undo messages (paste/move).
//=============================================================================
#ifndef SkCollaborationLimits_hpp
#define SkCollaborationLimits_hpp

#include "SkTools.hpp"

namespace SkSpreadSheet {

    //! Max copied JSON payload embedded in a collaboration Do message (paste/move).
    inline constexpr tSize kCollaborationPasteCopyMaxBytes = 384 * 1024;

    inline tBool IsCollaborationPastePayloadTooLarge(tSize sCopyBytes) {
        return sCopyBytes > kCollaborationPasteCopyMaxBytes;
    }

    inline const char* CollaborationPasteTooLargeMessage() {
        return "Copy-paste is too large for collaborative mode (max. 384 KB). "
               "Reduce the selection or split it into several operations.";
    }

} // namespace SkSpreadSheet

#endif // SkCollaborationLimits_hpp
