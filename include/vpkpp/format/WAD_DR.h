// ReSharper disable CppRedundantQualifier

#pragma once

#include <sourcepp/parser/Binary.h>

#include "../PackFile.h"

namespace vpkpp {

constexpr auto WAD_DR_SIGNATURE = sourcepp::parser::binary::makeFourCC("AGAR");
constexpr std::string_view WAD_DR_EXTENSION = ".wad";

class WAD_DR : public PackFileReadOnly {
public:
	/// Create a WAD (Danganronpa 1/2) file
	static std::unique_ptr<PackFile> create(const std::string& path);

	/// Open a WAD (Danganronpa 1/2) file
	[[nodiscard]] static std::unique_ptr<PackFile> open(const std::string& path, const EntryCallback& callback = nullptr);

	[[nodiscard]] std::optional<std::vector<std::byte>> readEntry(const std::string& path_) const override;

	[[nodiscard]] Attribute getSupportedEntryAttributes() const override;

protected:
	using PackFileReadOnly::PackFileReadOnly;

	uint64_t dataOffset = 0;

private:
	VPKPP_REGISTER_PACKFILE_OPEN(WAD_DR_EXTENSION, &WAD_DR::open);
};

} // namespace vpkpp
