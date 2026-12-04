//==============================================================================
// TestSkRoot
// le 15/09/2021
//==============================================================================
#include <iostream>

#if defined(__linux__)
#include <cstdio>
#include <execinfo.h>
#include <signal.h>
#include <unistd.h>

// Runs before other static constructors (priority 101). SkRoot_test dies in
// one of those constructors on Linux, before main prints anything.
static void SkTestCrash(int sSignal) {
    const char wMsg[] = "\nSkRoot_test fatal signal\n";
    (void)write(STDERR_FILENO, wMsg, sizeof(wMsg) - 1);
    void* wFrames[64];
    const int wCount = backtrace(wFrames, 64);
    backtrace_symbols_fd(wFrames, wCount, STDERR_FILENO);
    _exit(128 + sSignal);
}

__attribute__((constructor(101))) static void SkTestInstallCrash() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
    signal(SIGSEGV, SkTestCrash);
    signal(SIGABRT, SkTestCrash);
}
#endif

#include <cppunit/extensions/TestFactoryRegistry.h>
#include <cppunit/CompilerOutputter.h>
#include <cppunit/TestResult.h>
#include <cppunit/TestResultCollector.h>
#include <cppunit/TestRunner.h>
#include <cppunit/TextTestProgressListener.h>

#include <cppunit/BriefTestProgressListener.h>

//http://cppunit.sourceforge.net/doc/cvs/class_test_runner.html

int main(int argc, char* argv[]) {
    std::string testPath = (argc > 1) ? std::string(argv[1]) : "";
    // Create the event manager and test controller
    CppUnit::TestResult controller;

    // Add a listener that colllects test result
    CppUnit::TestResultCollector result;
    controller.addListener(&result);

    // Add a listener that print dots as test run.
    CPPUNIT_NS::BriefTestProgressListener progress;
    controller.addListener(&progress);

    // Add a listener that print dots as test run.
    //CppUnit::TexTestProgressListener progress;
    //controller.addListener(&progress);

    // Add the top suite to the test runner
    CppUnit::TestRunner runner;
    runner.addTest(CppUnit::TestFactoryRegistry::getRegistry().makeTest());
    try   {
        std::cout << "Running " << testPath << " .."<< std::endl;
        runner.run(controller, testPath);

        std::cerr << std::endl;

        // Print test in a compiler compatible format.
        CppUnit::CompilerOutputter outputter(&result, std::cerr);
        outputter.write();
    }
    catch (std::invalid_argument& e)  // Test path not resolved
    {
        std::cerr << std::endl
            << "ERROR: " << e.what()
            << std::endl;
        return 0;
    }
    return result.wasSuccessful() ? 0 : 1;
}
