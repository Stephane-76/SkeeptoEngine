//==============================================================================
// TestSkFile
// Test library SkAllocator
//==============================================================================

#include "../include/TestSkAllocator.hpp"

// Registers the fixture into the 'registry'
CPPUNIT_TEST_SUITE_REGISTRATION(TestSkAllocator);

// We can send it to the API of a feature 
TestSkAllocator::TestSkAllocator() :CPPUNIT_NS::TestFixture(), m_Application(nullptr) {
	m_Application = nullptr;
};


void TestSkAllocator::TestAllocator() {
#ifdef _DEBUG
	tInt wNb = 1000;
	tInt wModulo = wNb / 10;
#else 
	tInt wNb = 5000;
	tInt wModulo = wNb / 10;
#endif
	tInt wIndex = 0;

	//cout << "sizeof(SkTestAllocator)=" << sizeof(SkTestAllocator) << endl;
	tTestAllocator* wNew = new tTestAllocator();
	for (int wInd = 0; wInd < wNb; wInd++) {
		tClass* wClass;
		tie(wIndex,wClass) = m_Allocator.Alloc();
        if (wInd % wModulo==0) {
            //cout << "." << wInd << endl;
        }
	}
	
	tTestAllocator* wTestAllocator1= m_Allocator(4);
	wTestAllocator1->m_Variant1 = "Coucou St�phane";
	
	tTestAllocator* wTestAllocator2 = m_Allocator(4);

	CPPUNIT_ASSERT_MESSAGE("Variant equality ", wTestAllocator2->m_Variant1.String()== "Coucou St�phane");
	
	m_Allocator.Delete(8);
	for (int wInd = 1; wInd < 2000; wInd++) {
		int wIndex = rand() % 2000 ;
        if (!m_Allocator.IsNullptr(wIndex)) {
			m_Allocator.Delete(wIndex);
		}
	}
	tInt wIndex2; 
	tClass* wClass;
	tie (wIndex2,wClass) = m_Allocator.Alloc();
	for (int wInd = 0; wInd < wNb; wInd++) {
        if (!m_Allocator.IsNullptr(wInd)) {
            m_Allocator.Delete(wInd);
        }
		//if (i % wModulo==0) cout << ". " << i << endl;
	}

 	delete(wNew);
}

void TestSkAllocator::TestIsAllocated() {
	// Small tracks (4 elements) so that the six elements below span two tracks.
	typedef tAllocator<tTestAllocator, tAllocatorRef, 4> tSmallAllocator;
	tSmallAllocator wAllocator;
	tAllocatorRef wRef[6];
	tTestAllocator* wElem[6];
	for (tInt wIndex = 0; wIndex < 6; wIndex++) {
		tie(wRef[wIndex], wElem[wIndex]) = wAllocator.Alloc();
		CPPUNIT_ASSERT_MESSAGE("live element", wAllocator.IsAllocated(wElem[wIndex]));
	}

	// Pointers that are not elements of the allocator.
	CPPUNIT_ASSERT_MESSAGE("nullptr", !wAllocator.IsAllocated(nullptr));
	tTestAllocator wOutside;
	CPPUNIT_ASSERT_MESSAGE("object outside the allocator", !wAllocator.IsAllocated(&wOutside));
	const tTestAllocator* wInsideSlot =
		reinterpret_cast<const tTestAllocator*>(reinterpret_cast<const tChar*>(wElem[0]) + 1);
	CPPUNIT_ASSERT_MESSAGE("address inside a slot", !wAllocator.IsAllocated(wInsideSlot));

	// Deleted element of a track that stays alive: the slot is empty.
	CPPUNIT_ASSERT(wAllocator.Delete(wRef[1]));
	CPPUNIT_ASSERT_MESSAGE("deleted element", !wAllocator.IsAllocated(wElem[1]));
	CPPUNIT_ASSERT_MESSAGE("neighbor of a deleted element", wAllocator.IsAllocated(wElem[0]) && wAllocator.IsAllocated(wElem[2]));

	// Deleting every element of the second track frees the track: the pointers are dangling and
	// must be rejected without being read.
	CPPUNIT_ASSERT(wAllocator.Delete(wRef[4]));
	CPPUNIT_ASSERT_MESSAGE("last element of a track", wAllocator.IsAllocated(wElem[5]));
	CPPUNIT_ASSERT(wAllocator.Delete(wRef[5]));
	CPPUNIT_ASSERT_MESSAGE("element of a freed track", !wAllocator.IsAllocated(wElem[4]) && !wAllocator.IsAllocated(wElem[5]));
	CPPUNIT_ASSERT_MESSAGE("first track untouched", wAllocator.IsAllocated(wElem[3]));

	// A new allocation is live again.
	tAllocatorRef wNewRef;
	tTestAllocator* wNewElem;
	tie(wNewRef, wNewElem) = wAllocator.Alloc();
	CPPUNIT_ASSERT_MESSAGE("new element", wAllocator.IsAllocated(wNewElem));
}

void TestSkAllocator::setUp() {
	m_Application = tApplication::Instance();
};

void TestSkAllocator::tearDown() {
}
