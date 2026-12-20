#include <gtest/gtest.h>
#include "version.h"
TEST(VersionCounter, greaterOrLess)
{
    depo::core::VersionToken vc{3};
    depo::core::VersionToken vc2{2};
    EXPECT_GT(vc, vc2);
    vc.setVersion(1);
    EXPECT_LT(vc, vc2);
}


TEST(VersionCounter, formatting)
{
    depo::core::VersionToken vc{"v008"};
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
    depo::core::VersionToken vc{"v076"};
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
    depo::core::VersionToken vc{"v076"};
    ASSERT_EQ(vc.str(), "v076");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 76);
}
TEST(VersionCounter, versionDigitCtor)
{
    depo::core::VersionToken vc{13, 4};
    ASSERT_EQ(vc.str(), "v0013");
    ASSERT_EQ(vc.digits(), 4);
    ASSERT_EQ(vc.count(), 13);
}
TEST(VersionCounter, versionCtor)
{
    depo::core::VersionToken vc{120};
    ASSERT_EQ(vc.str(), "v120");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 120);
}
TEST(VersionCounter, defaultCtor)
{
    depo::core::VersionToken vc;
    ASSERT_EQ(vc.str(), "v001");
    ASSERT_EQ(vc.digits(), 3);
    ASSERT_EQ(vc.count(), 1);
}