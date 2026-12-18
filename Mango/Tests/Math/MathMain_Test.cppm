export module Mango.Test.Math;

import :Vec;
import Mango;

export namespace Mango::Test::Math {
    void TestSuite()
    {
        VecTest();
        
        Logger::Info("Test completed: Math");
    }
} // namespace Mango::Test::Math
