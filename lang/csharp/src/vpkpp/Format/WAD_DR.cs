using System;

namespace sourcepp.vpkpp.Format;

using OpenPropertyRequest = Func<PackFile, OpenProperty, byte[]>;

using EntryCallback = Action<string, Entry>;

public class WAD_DR : PackFile
{
	protected WAD_DR(nint handle, bool managed = true) : base(handle, managed)
	{
	}

	public static WAD_DR? Create(string path)
	{
		var handle = DLL.vpkpp_wad_dr_create(path);
		return handle == nint.Zero ? null : new WAD_DR(handle);
	}

	public new static WAD_DR? Open(string path, EntryCallback? callback = null, OpenPropertyRequest? _ = null)
	{
		var handle = DLL.vpkpp_wad_dr_open(path, callback is not null ? (entryPath, entry) =>
		{
			callback(entryPath, new Entry(entry, false));
		} : null);
		return handle == nint.Zero ? null : new WAD_DR(handle);
	}
}
