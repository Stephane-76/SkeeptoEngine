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
