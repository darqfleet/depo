#include <gtest/gtest.h>
#include "version.h"
TEST(VersionCounter, formatting)
{
    depo::core::VersionCounter vc{"v008"};
    vc.setDigits(5);
    ASSERT_EQ(vc.str(), "v00008");
    vc.setDigits(1);
    ASSERT_EQ(vc.str(), "v8");
    vc.setDigits(0);
    ASSERT_EQ(vc.str(), "v8");
    vc.setVersion(123);
    ASSERT_EQ(vc.str(), "v123");


}

TEST(VersionCounter, next)
{
    depo::core::VersionCounter vc{"v076"};
    vc.next();
    ASSERT_EQ(vc.str(), "v077");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 77);
    vc++;
    ASSERT_EQ(vc.str(), "v078");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 78);
}
TEST(VersionCounter, fromStringCtor)
{
    depo::core::VersionCounter vc{"v076"};
    ASSERT_EQ(vc.str(), "v076");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 76);
}
TEST(VersionCounter, versionDigitCtor)
{
    depo::core::VersionCounter vc{13, 4};
    ASSERT_EQ(vc.str(), "v0013");
    ASSERT_EQ(vc.digits(), 4);
    ASSERT_EQ(vc.count(), 13);
}
TEST(VersionCounter, versionCtor)
{
    depo::core::VersionCounter vc{120};
    ASSERT_EQ(vc.str(), "v120");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 120);
}
TEST(VersionCounter, defaultCtor)
{
    depo::core::VersionCounter vc;
    ASSERT_EQ(vc.str(), "v001");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 1);
}