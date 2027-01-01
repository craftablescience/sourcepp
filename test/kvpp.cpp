// ReSharper disable CppDFATimeOver

#include <gtest/gtest.h>

#include <kvpp/kvpp.h>
#include <sourcepp/FS.h>

using namespace kvpp;
using namespace kvpp::literals;
using namespace sourcepp;

TEST(kvpp, dmx_binary_v1_legacy) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v1_legacy.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY_OLD);
	EXPECT_EQ(dmx.getEncodingVersion(), 1);
	EXPECT_EQ(dmx.getFormatType(), "dmx");
	EXPECT_EQ(dmx.getFormatVersion(), 1);
	EXPECT_EQ(dmx.getElementCount(), 7);
}

TEST(kvpp, dmx_binary_v2_pcf_v1_read) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v2_pcf_v1.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 2);
	EXPECT_EQ(dmx.getFormatType(), "pcf");
	EXPECT_EQ(dmx.getFormatVersion(), 1);
	EXPECT_EQ(dmx.getElementCount(), 937);
}

TEST(kvpp, dmx_binary_v3_model_v15_read) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v3_model_v15.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 3);
	EXPECT_EQ(dmx.getFormatType(), "model");
	EXPECT_EQ(dmx.getFormatVersion(), 15);
	EXPECT_EQ(dmx.getElementCount(), 40);
}

TEST(kvpp, dmx_binary_v3_pcf_v2_read) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v3_pcf_v2.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 3);
	EXPECT_EQ(dmx.getFormatType(), "pcf");
	EXPECT_EQ(dmx.getFormatVersion(), 2);
	EXPECT_EQ(dmx.getElementCount(), 43);
}

TEST(kvpp, dmx_binary_v4_read) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v4_pcf_v2.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 4);
	EXPECT_EQ(dmx.getFormatType(), "pcf");
	EXPECT_EQ(dmx.getFormatVersion(), 2);
	EXPECT_EQ(dmx.getElementCount(), 69);
}

TEST(kvpp, dmx_binary_v5_read) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v5_pcf_v2.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 5);
	EXPECT_EQ(dmx.getFormatType(), "pcf");
	EXPECT_EQ(dmx.getFormatVersion(), 2);
	EXPECT_EQ(dmx.getElementCount(), 473);
}

TEST(kvpp, dmx_binary_v6_dmx_v20) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v6_dmx_v20.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 6);
	EXPECT_EQ(dmx.getFormatType(), "dmx");
	EXPECT_EQ(dmx.getFormatVersion(), 20);
	EXPECT_EQ(dmx.getElementCount(), 14);
}

TEST(kvpp, dmx_binary_v9_model_v22) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v9_model_v22.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 9);
	EXPECT_EQ(dmx.getFormatType(), "model");
	EXPECT_EQ(dmx.getFormatVersion(), 22);
	EXPECT_EQ(dmx.getElementCount(), 702);
}

TEST(kvpp, dmx_binary_v9_vtex_v1) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_v9_vtex_v1.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY);
	EXPECT_EQ(dmx.getEncodingVersion(), 9);
	EXPECT_EQ(dmx.getFormatType(), "vtex");
	EXPECT_EQ(dmx.getFormatVersion(), 1);
	EXPECT_EQ(dmx.getElementCount(), 5);
}

TEST(kvpp, dmx_binary_seqids_v9_vtex_v1) {
	const DMX dmx{fs::readFileBuffer(ASSET_ROOT "kvpp/dmx/binary_seqids_v9_vtex_v1.dmx")};
	ASSERT_TRUE(dmx);
	EXPECT_EQ(dmx.getEncodingType(), DMX::ENCODING_BINARY_SEQIDS);
	EXPECT_EQ(dmx.getEncodingVersion(), 9);
	EXPECT_EQ(dmx.getFormatType(), "vtex");
	EXPECT_EQ(dmx.getFormatVersion(), 1);
	EXPECT_EQ(dmx.getElementCount(), 5);
}

TEST(kvpp, read_empty) {
	const KV1 kv1{""};
	EXPECT_TRUE(kv1.getChildren().empty());
}

TEST(kvpp, write_empty) {
	KV1Writer kv1Writer;
	EXPECT_TRUE(kv1Writer.getChildren().empty());

	const KV1 kv1{kv1Writer.bake()};
	EXPECT_TRUE(kv1.getChildren().empty());
}

TEST(kvpp, read_block) {
	const auto kv1 = R"(
"block"
{
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "block");
	EXPECT_STREQ(kv1[0].getValue().data(), "");
	EXPECT_TRUE(kv1[0].getChildren().empty());
}

TEST(kvpp, write_block) {
	KV1Writer kv1Writer;
	kv1Writer.addChild("block");

	ASSERT_EQ(kv1Writer.getChildren().size(), 1);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "block");
	EXPECT_STREQ(kv1Writer[0].getValue().data(), "");
	EXPECT_TRUE(kv1Writer[0].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "block");
	EXPECT_STREQ(kv1[0].getValue().data(), "");
	EXPECT_TRUE(kv1[0].getChildren().empty());
}

TEST(kvpp, read_blocks) {
	const auto kv1 = R"(
"block1"
{
}
"block2"
{
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 2);
	EXPECT_STREQ(kv1[0].getKey().data(), "block1");
	EXPECT_STREQ(kv1[0].getValue().data(), "");
	EXPECT_TRUE(kv1[0].getChildren().empty());
	EXPECT_STREQ(kv1[1].getKey().data(), "block2");
	EXPECT_STREQ(kv1[1].getValue().data(), "");
	EXPECT_TRUE(kv1[1].getChildren().empty());
}

TEST(kvpp, write_blocks) {
	KV1Writer kv1Writer;
	kv1Writer["block1"] = "";
	kv1Writer["block2"] = "";

	ASSERT_EQ(kv1Writer.getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "block1");
	EXPECT_STREQ(kv1Writer[0].getValue().data(), "");
	EXPECT_TRUE(kv1Writer[0].getChildren().empty());
	EXPECT_STREQ(kv1Writer[1].getKey().data(), "block2");
	EXPECT_STREQ(kv1Writer[1].getValue().data(), "");
	EXPECT_TRUE(kv1Writer[1].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 2);
	EXPECT_STREQ(kv1[0].getKey().data(), "block1");
	EXPECT_STREQ(kv1[0].getValue().data(), "");
	EXPECT_TRUE(kv1[0].getChildren().empty());
	EXPECT_STREQ(kv1[1].getKey().data(), "block2");
	EXPECT_STREQ(kv1[1].getValue().data(), "");
	EXPECT_TRUE(kv1[1].getChildren().empty());
}

TEST(kvpp, read_keys) {
	const auto kv1 = R"(
"keys"
{
    "test"   "1"
    "test 2"  0
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "0");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
}

TEST(kvpp, write_keys) {
	KV1Writer kv1Writer;
	kv1Writer["keys"]["test"] = 1;
	kv1Writer["keys"]["test 2"] = 0;

	ASSERT_EQ(kv1Writer.getChildren().size(), 1);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1Writer["keys"].getValue().data(), "");
	ASSERT_EQ(kv1Writer["keys"].getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1Writer["keys"]["test"].getValue().data(), "1");
	EXPECT_TRUE(kv1Writer["keys"]["test"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1Writer["keys"]["test 2"].getValue().data(), "0");
	EXPECT_TRUE(kv1Writer["keys"]["test 2"].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "0");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
}

TEST(kvpp, read_escaped) {
	const KV1 kv1{R"(
"\"keys\""
{
    "te\"st"  "\\1\in"
    "test\t2"  0\n
}
)", true};
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "\"keys\"");
	EXPECT_STREQ(kv1["\"keys\""].getValue().data(), "");
	ASSERT_EQ(kv1["\"keys\""].getChildren().size(), 2);
	EXPECT_STREQ(kv1["\"keys\""][0].getKey().data(), "te\"st");
	EXPECT_STREQ(kv1["\"keys\""]["te\"st"].getValue().data(), "\\1\\in");
	EXPECT_TRUE(kv1["\"keys\""]["te\"st"].getChildren().empty());
	EXPECT_STREQ(kv1["\"keys\""][1].getKey().data(), "test\t2");
	EXPECT_STREQ(kv1["\"keys\""]["test\t2"].getValue().data(), "0\n");
	EXPECT_TRUE(kv1["\"keys\""]["test\t2"].getChildren().empty());
}

TEST(kvpp, write_escaped) {
	KV1Writer kv1Writer{"", true};
	kv1Writer["\"keys\""]["te\"st"] = R"(\1\in)";
	kv1Writer["\"keys\""]["test\t2"] = "0\n";

	ASSERT_EQ(kv1Writer.getChildren().size(), 1);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "\"keys\"");
	EXPECT_STREQ(kv1Writer["\"keys\""].getValue().data(), "");
	ASSERT_EQ(kv1Writer["\"keys\""].getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer["\"keys\""][0].getKey().data(), "te\"st");
	EXPECT_STREQ(kv1Writer["\"keys\""]["te\"st"].getValue().data(), "\\1\\in");
	EXPECT_TRUE(kv1Writer["\"keys\""]["te\"st"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["\"keys\""][1].getKey().data(), "test\t2");
	EXPECT_STREQ(kv1Writer["\"keys\""]["test\t2"].getValue().data(), "0\n");
	EXPECT_TRUE(kv1Writer["\"keys\""]["test\t2"].getChildren().empty());

	KV1 kv1{kv1Writer.bake(), true};

	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "\"keys\"");
	EXPECT_STREQ(kv1["\"keys\""].getValue().data(), "");
	ASSERT_EQ(kv1["\"keys\""].getChildren().size(), 2);
	EXPECT_STREQ(kv1["\"keys\""][0].getKey().data(), "te\"st");
	EXPECT_STREQ(kv1["\"keys\""]["te\"st"].getValue().data(), "\\1\\in");
	EXPECT_TRUE(kv1["\"keys\""]["te\"st"].getChildren().empty());
	EXPECT_STREQ(kv1["\"keys\""][1].getKey().data(), "test\t2");
	EXPECT_STREQ(kv1["\"keys\""]["test\t2"].getValue().data(), "0\n");
	EXPECT_TRUE(kv1["\"keys\""]["test\t2"].getChildren().empty());
}

TEST(kvpp, read_comments) {
	const auto kv1 = R"(
"keys"
{   // cool
    "test"   "1" // so nice
    "test 2"  0  // here's another one
}
// Wowie
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "0");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
}

TEST(kvpp, read_subkeys) {
	auto kv1 = R"(
"keys"
{
    "test"   "1"
	{
		"sub test" whatever
		$ignore_z  1
	}
    "test 2"
	{
	}
	"test 3" "1"
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	ASSERT_EQ(kv1["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1["keys"]["test 3"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test 3"].getChildren().empty());
}

TEST(kvpp, write_subkeys) {
	KV1Writer kv1Writer;
	kv1Writer["keys"]["test"] = 1;
	kv1Writer["keys"]["test"]["sub test"] = "whatever";
	kv1Writer["keys"]["test"]["$ignore_z"] = 1;
	kv1Writer["keys"]["test 2"] = "";
	kv1Writer["keys"]["test 3"] = 1;

	ASSERT_EQ(kv1Writer.getChildren().size(), 1);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1Writer["keys"].getValue().data(), "");
	ASSERT_EQ(kv1Writer["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1Writer["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1Writer["keys"]["test"].getValue().data(), "1");
	ASSERT_EQ(kv1Writer["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1Writer["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1Writer["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1Writer["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1Writer["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1Writer["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1Writer["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1Writer["keys"]["test 3"].getValue().data(), "1");
	EXPECT_TRUE(kv1Writer["keys"]["test 3"].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	ASSERT_EQ(kv1["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1["keys"]["test 3"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test 3"].getChildren().empty());
}

TEST(kvpp, read_conditionals) {
	auto kv1 = R"(
"keys"
{
    "test"   "1"    [$WIN32]
	{
		"sub test" whatever
		$ignore_z  1
	}
    "test 2"
	{
	}
	"test 3" "1"  [$GAME_CONSOLE && !$WIN32]
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	EXPECT_STREQ(kv1["keys"]["test"].getConditional().data(), "$WIN32");
	ASSERT_EQ(kv1["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1["keys"]["test 3"].getValue().data(), "1");
	EXPECT_STREQ(kv1["keys"]["test 3"].getConditional().data(), "$GAME_CONSOLE && !$WIN32");
	EXPECT_TRUE(kv1["keys"]["test 3"].getChildren().empty());
}

TEST(kvpp, write_conditionals) {
	KV1Writer kv1Writer;
	kv1Writer["keys"]["test"] = 1;
	kv1Writer["keys"]["test"].setConditional("$WIN32");
	kv1Writer["keys"]["test"]["sub test"] = "whatever";
	kv1Writer["keys"]["test"]["$ignore_z"] = 1;
	kv1Writer["keys"]["test 2"] = "";
	kv1Writer["keys"]["test 3"] = 1;
	kv1Writer["keys"]["test 3"].setConditional("$GAME_CONSOLE && !$WIN32");

	ASSERT_EQ(kv1Writer.getChildren().size(), 1);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1Writer["keys"].getValue().data(), "");
	ASSERT_EQ(kv1Writer["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1Writer["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1Writer["keys"]["test"].getValue().data(), "1");
	EXPECT_STREQ(kv1Writer["keys"]["test"].getConditional().data(), "$WIN32");
	ASSERT_EQ(kv1Writer["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1Writer["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1Writer["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1Writer["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1Writer["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1Writer["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1Writer["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1Writer["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1Writer["keys"]["test 3"].getValue().data(), "1");
	EXPECT_STREQ(kv1Writer["keys"]["test 3"].getConditional().data(), "$GAME_CONSOLE && !$WIN32");
	EXPECT_TRUE(kv1Writer["keys"]["test 3"].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "keys");
	EXPECT_STREQ(kv1["keys"].getValue().data(), "");
	ASSERT_EQ(kv1["keys"].getChildren().size(), 3);
	EXPECT_STREQ(kv1["keys"][0].getKey().data(), "test");
	EXPECT_STREQ(kv1["keys"]["test"].getValue().data(), "1");
	EXPECT_STREQ(kv1["keys"]["test"].getConditional().data(), "$WIN32");
	ASSERT_EQ(kv1["keys"]["test"].getChildren().size(), 2);
	EXPECT_STREQ(kv1["keys"]["test"][0].getKey().data(), "sub test");
	EXPECT_STREQ(kv1["keys"]["test"]["sub test"].getValue().data(), "whatever");
	EXPECT_TRUE(kv1["keys"]["test"]["sub test"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"]["test"][1].getKey().data(), "$ignore_z");
	EXPECT_STREQ(kv1["keys"]["test"]["$ignore_z"].getValue().data(), "1");
	EXPECT_TRUE(kv1["keys"]["test"]["$ignore_z"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][1].getKey().data(), "test 2");
	EXPECT_STREQ(kv1["keys"]["test 2"].getValue().data(), "");
	EXPECT_TRUE(kv1["keys"]["test 2"].getChildren().empty());
	EXPECT_STREQ(kv1["keys"][2].getKey().data(), "test 3");
	EXPECT_STREQ(kv1["keys"]["test 3"].getValue().data(), "1");
	EXPECT_STREQ(kv1["keys"]["test 3"].getConditional().data(), "$GAME_CONSOLE && !$WIN32");
	EXPECT_TRUE(kv1["keys"]["test 3"].getChildren().empty());
}

TEST(kvpp, read_multiple) {
	const auto kv1 = R"(
entity 0
entity 1
entity 2
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 3);
	for (int i = 0; i < kv1.getChildCount("entity"); i++) {
		EXPECT_STREQ(kv1[i].getKey().data(), "entity");
		EXPECT_EQ(kv1("entity", i).getValue<int>(), i);
		EXPECT_TRUE(kv1("entity", i).getChildren().empty());
	}
}

TEST(kvpp, write_multiple) {
	KV1Writer kv1Writer;
	kv1Writer.addChild("entity", 0);
	kv1Writer.addChild("entity", 1);
	kv1Writer.addChild("entity", 2);

	ASSERT_EQ(kv1Writer.getChildren().size(), 3);
	for (int i = 0; i < kv1Writer.getChildCount("entity"); i++) {
		EXPECT_STREQ(kv1Writer[i].getKey().data(), "entity");
		EXPECT_EQ(kv1Writer("entity", i).getValue<int>(), i);
		EXPECT_TRUE(kv1Writer("entity", i).getChildren().empty());
	}

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 3);
	for (int i = 0; i < kv1.getChildCount("entity"); i++) {
		EXPECT_STREQ(kv1[i].getKey().data(), "entity");
		EXPECT_EQ(kv1("entity", i).getValue<int>(), i);
		EXPECT_TRUE(kv1("entity", i).getChildren().empty());
	}
}

TEST(kvpp, read_includes) {
	const auto kv1 = R"(
#base "resources\parent.res"

resources\child.res
{
}
)"_kv1;
	ASSERT_EQ(kv1.getChildren().size(), 2);
	EXPECT_STREQ(kv1[0].getKey().data(), "#base");
	EXPECT_STREQ(kv1["#base"].getValue().data(), "resources\\parent.res");
	EXPECT_TRUE(kv1["#base"].getChildren().empty());
	EXPECT_STREQ(kv1[1].getKey().data(), "resources\\child.res");
	EXPECT_STREQ(kv1["resources\\child.res"].getValue().data(), "");
	EXPECT_TRUE(kv1["resources\\child.res"].getChildren().empty());
}

TEST(kvpp, write_includes) {
	KV1Writer kv1Writer;
	kv1Writer["#base"] = "resources\\parent.res";
	kv1Writer.addChild("resources\\child.res");

	ASSERT_EQ(kv1Writer.getChildren().size(), 2);
	EXPECT_STREQ(kv1Writer[0].getKey().data(), "#base");
	EXPECT_STREQ(kv1Writer["#base"].getValue().data(), "resources\\parent.res");
	EXPECT_TRUE(kv1Writer["#base"].getChildren().empty());
	EXPECT_STREQ(kv1Writer[1].getKey().data(), "resources\\child.res");
	EXPECT_STREQ(kv1Writer["resources\\child.res"].getValue().data(), "");
	EXPECT_TRUE(kv1Writer["resources\\child.res"].getChildren().empty());

	KV1 kv1{kv1Writer.bake()};

	ASSERT_EQ(kv1.getChildren().size(), 2);
	EXPECT_STREQ(kv1[0].getKey().data(), "#base");
	EXPECT_STREQ(kv1["#base"].getValue().data(), "resources\\parent.res");
	EXPECT_TRUE(kv1["#base"].getChildren().empty());
	EXPECT_STREQ(kv1[1].getKey().data(), "resources\\child.res");
	EXPECT_STREQ(kv1["resources\\child.res"].getValue().data(), "");
	EXPECT_TRUE(kv1["resources\\child.res"].getChildren().empty());
}

TEST(kvpp, binary_read) {
	KV1Binary kv1{fs::readFileBuffer(ASSET_ROOT "kvpp/kv1/binary.vdf")};
	ASSERT_EQ(kv1.getChildren().size(), 1);
	EXPECT_STREQ(kv1[0].getKey().data(), "");
	ASSERT_EQ(kv1[0].getChildCount(), 3);
	EXPECT_EQ(kv1[0][0].getKey(), "cache_version");
	EXPECT_EQ(kv1[0][0].getValue<int32_t>(), 2);
	EXPECT_EQ(kv1[0][1].getKey(), "last_cleanup_time");
	EXPECT_EQ(kv1[0][1].getValue<int32_t>(), 1748512603);
	EXPECT_EQ(kv1[0][2].getKey(), "0");
	ASSERT_EQ(kv1[0][2].getChildCount(), 3486);
	EXPECT_EQ(kv1[0][2][2].getKey(), "10");
	ASSERT_EQ(kv1[0][2][2].getChildCount(), 10);
	EXPECT_EQ(kv1[0][2][2][0].getKey(), "0f");
	EXPECT_EQ(kv1[0][2][2][0].getValue<std::string>(), "library_600x900.jpg");
	EXPECT_EQ(kv1[0][2][2][1].getKey(), "1f");
	EXPECT_EQ(kv1[0][2][2][1].getValue<std::string>(), "library_hero.jpg");
	EXPECT_EQ(kv1[0][2][2][2].getKey(), "2f");
	EXPECT_EQ(kv1[0][2][2][2].getValue<std::string>(), "logo.png");
	EXPECT_EQ(kv1[0][2][2][3].getKey(), "3f");
	EXPECT_EQ(kv1[0][2][2][3].getValue<std::string>(), "header.jpg");
	EXPECT_EQ(kv1[0][2][2][4].getKey(), "4f");
	EXPECT_EQ(kv1[0][2][2][4].getValue<std::string>(), "6b0312cda02f5f777efa2f3318c307ff9acafbb5.jpg");
	EXPECT_EQ(kv1[0][2][2][5].getKey(), "5f");
	EXPECT_EQ(kv1[0][2][2][5].getValue<std::string>(), "library_hero_blur.jpg");
	EXPECT_EQ(kv1[0][2][2][6].getKey(), "ma");
	EXPECT_EQ(kv1[0][2][2][6].getValue<int32_t>(), 8);
	EXPECT_EQ(kv1[0][2][2][7].getKey(), "change");
	EXPECT_EQ(kv1[0][2][2][7].getValue<int32_t>(), 28611866);
	EXPECT_EQ(kv1[0][2][2][8].getKey(), "v");
	EXPECT_EQ(kv1[0][2][2][8].getValue<int32_t>(), 3);
	EXPECT_EQ(kv1[0][2][2][9].getKey(), "ct");
	EXPECT_EQ(kv1[0][2][2][9].getValue<int32_t>(), 1745898428);
}
