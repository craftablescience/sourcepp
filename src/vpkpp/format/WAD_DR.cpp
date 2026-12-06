// ReSharper disable CppRedundantQualifier

#include <vpkpp/format/WAD_DR.h>

#include <filesystem>

#include <FileStream.h>

using namespace sourcepp;
using namespace vpkpp;

std::unique_ptr<PackFile> WAD_DR::create(const std::string& path) {
	{
		FileStream stream{path, FileStream::OPT_TRUNCATE | FileStream::OPT_CREATE_IF_NONEXISTENT};
		stream
			.write(WAD_DR_SIGNATURE)
			.write<uint32_t>(1)
			.write<uint32_t>(1)
			.write<uint32_t>(0)
			.write<uint32_t>(0)
			.write<uint32_t>(1)
			.write<uint32_t>(0)
			.write<uint32_t>(0);
	}
	return WAD_DR::open(path);
}

std::unique_ptr<PackFile> WAD_DR::open(const std::string& path, const EntryCallback& callback) {
	if (!std::filesystem::exists(path)) {
		// File does not exist
		return nullptr;
	}

	auto* wadDR = new WAD_DR{path};
	auto packFile = std::unique_ptr<PackFile>(wadDR);

	FileStream reader{wadDR->fullFilePath};
	reader.seek_in(0);

	if (
		reader.read<uint32_t>() != WAD_DR_SIGNATURE ||
		reader.read<uint32_t>() != 1 ||
		reader.read<uint32_t>() != 1
	) {
		// File is not a WAD_DR
		return nullptr;
	}
	reader.seek_in(reader.read<uint32_t>(), std::ios::cur);

	const auto entryCount = reader.read<uint32_t>();
	for (uint32_t i = 0; i < entryCount; i++) {
		Entry entry = createNewEntry();

		auto entryPath = wadDR->cleanEntryPath(reader.read_string(reader.read<uint32_t>()));

		entry.length = reader.read<uint64_t>();
		entry.offset = reader.read<uint64_t>();

		wadDR->entries.emplace(entryPath, entry);

		if (callback) {
			callback(entryPath, entry);
		}
	}

	// We don't care about the tree, but it has to be read in to find the starting offset of file data
	const auto dirCount = reader.read<uint32_t>();
	for (uint32_t i = 0; i < dirCount; i++) {
		reader.skip_in(reader.read<uint32_t>()); // full path to directory
		const auto subentryCount = reader.read<uint32_t>();
		for (uint32_t j = 0; j < subentryCount; j++) {
			reader
				.skip_in(reader.read<uint32_t>()) // filename
				.skip_in(1); // is directory?
		}
	}
	wadDR->dataOffset = reader.tell_in();

	return packFile;
}

std::optional<std::vector<std::byte>> WAD_DR::readEntry(const std::string& path_) const {
	const auto path = this->cleanEntryPath(path_);
	const auto entry = this->findEntry(path);
	if (!entry) {
		return std::nullopt;
	}
	if (entry->unbaked) {
		return readUnbakedEntry(*entry);
	}

	// It's baked into the file on disk
	FileStream stream{this->fullFilePath};
	if (!stream) {
		return std::nullopt;
	}
	stream.seek_in_u(this->dataOffset + entry->offset);
	return stream.read_bytes(entry->length);
}

Attribute WAD_DR::getSupportedEntryAttributes() const {
	using enum Attribute;
	return LENGTH;
}
