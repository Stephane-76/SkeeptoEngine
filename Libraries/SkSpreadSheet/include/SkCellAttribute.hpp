//=============================================================================
// SkSpreadSheet CellAttribute 
//=============================================================================
#ifndef SkCellAttribute_hpp
#define SkCellAttribute_hpp

#include <SkModelClass.hpp>
#include "../include/SkCell.hpp"

namespace SkSpreadSheet {
    //! tCellAttribute ========================================================
    class alignas(SkAlign) tCellAttribute : public tCell {
    private:
        tSharedString			m_Name;
        // Host cell allocator ref is stored in tItem::m_RowAllocatorRef.
        // A dedicated field would grow every attribute by one tAllocatorRef
        // plus alignment padding. m_RowAllocatorRef is unused as a row ref
        // because Row()/RowIndex() resolve through Host().
        // tAllocatorRef			m_HostCellRef;
    public:
        /// @brief Constructor
        tCellAttribute();
        
        /// @brief Constructor with name
        /// @param[in] sName tString
        tCellAttribute(tString sName);

        /// @brief Copy constructor
        /// @param[in] sCellAttribute const tCellAttribute&
        tCellAttribute(const tCellAttribute& sCellAttribute);

        /// @brief Set name
        /// @param[in] sName tString
        void Name(tString sName);
        
        /// @brief Get name
        /// @return tString
        tString Name();

        /// @brief Bind this attribute to its host grid cell.
        ///        Stores the host cell allocator ref in m_RowAllocatorRef.
        /// @param[in] sHost tCell*
        void Host(tCell* sHost);

        /// @brief Return the host grid cell, or nullptr if unbound.
        ///        Reads the host cell allocator ref from m_RowAllocatorRef.
        /// @return tCell*
        tCell* Host() const;

        /// @brief Return reference of cell like A1.coucou
        /// @param[in] sSheetName tBool
        /// @return tString
        const tString StrRef(tBool sSheetName=false) const;
        
        /// @brief        Writer Json.
        /// @param[in]    sWriter Writer<StringBuffer>*
        /// @param[in]    sR1C1 tBool
        /// @param[in]    sDiff tPoint* (for copy diff)
        void Json(Writer<StringBuffer>* sWriter,tBool sR1C1 = false,tPoint* sDiff = nullptr) override;
        
        /// @brief Operator < for sorting
        /// @param[in] sCellAttribute const tCellAttribute&
        /// @return tBool
        tBool operator < (const tCellAttribute& sCellAttribute) const;

#ifdef _DEBUGSK
        /// @brief Debug
        /// @return tString
        tString Debug();
#endif
        
#ifdef checksp
        /// @brief Integrity check.
        void Check();
#endif
    };

    typedef vector<tCellAttribute*> tVectorCellAttribute;

}; // End of namespace

#endif
