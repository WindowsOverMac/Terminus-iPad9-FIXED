/*
 * Terminus target profile for iPad12,1 (iPad 9 Wi-Fi) on iPadOS 27.0.1 (24A446)
 * Generated with OffsetFinder2 (https://github.com/c22dev/OffsetFinder2)
 * from kernelcache.release.ipad12p of
 * iPad_10.2_2021_27.0.1_24A446_Restore.ipsw.
 *
 * ANE carrier facts below use the hardware-validated A13/24A446 values from
 * Terminus' iphone12,8-24A446 row (235/236, 91/92, postLink 0), matching
 * read_h12_template. OffsetFinder2's unoverridden automatic derivation for
 * the 24A446 AppleH11ANEInterface kext returns 237/238, 93/94, 0x2710 which
 * conflicts with those template planes.
 *
 * The three *DataBase addresses below are OffsetFinder2's chained-fixup
 * derivation (base = __TEXT vmaddr - 0x8000). On-device iPad12,1/24A446
 * PROOF_BULK showed these fail and the +0x8000 values (matching Terminus'
 * validated iphone12,8-24A446 row) are required; target_profile.m now uses
 * +0x8000 by default (define IPAD9_FIXUP_BASE_KERNELCACHE_EXACT=1 for these).
 *
 * Paste this entry into kProfiles[] in sources/krw/target_profile.m.
 */

    {
        .identifier = "ipad12,1-24A446",
        .machine = "iPad12,1",
        .build = "24A446",
        .capabilities = KRWCapabilityBootKCRead | KRWCapabilityBootKCWrite |
            KRWCapabilityUnalignedBufferIO | KRWCapabilityExactRelayRestore |
            KRWCapabilityTransientZeroWrite | KRWCapabilityArbitraryMappedRead |
            KRWCapabilityArbitraryMappedWrite | KRWCapabilityCrossQwordIO |
            KRWCapabilityCrossPageIO | KRWCapabilityNeighborPreserving |
            KRWCapabilityPersistentLifecycle,
        .staticKernelBase = 0xfffffff00700c000ULL,
        .imageSize = 0x3ea0000ULL,
        .traceRingBase = 0xfffffff00ae6acc8ULL,
        .traceRingCounter = 0xfffffff00ae82cc8ULL,
        .scratchBase = 0xfffffff00ac59000ULL,
        .scratchSize = 0x3000ULL,
        .textExecBase = 0xfffffff00a098000ULL,
        .textExecProbeSize = 0x100000ULL,
        .hostVMInfo64ControlBase = 0xfffffff00ab8c0f0ULL,
        .hostVMInfo64DataBase = 0xfffffff00ac19650ULL,
        .hostVMInfo64Size = 0x1a0,
        .bulkReadControlBase = 0xfffffff00ab8c1e0ULL,
        .bulkReadDataBase = 0xfffffff00ac198ecULL,
        .bulkReadFlavor = 3,
        .bulkReadCount = 4,
        .bulkReadAckControlBase = 0xfffffff00ab8c118ULL,
        .bulkReadAckDataBase = 0xfffffff00ac197f0ULL,
        .bulkReadAckFlavor = 5,
        .bulkReadAckCount = 12,
        .readPostObjectLinkOffset = 0x0,
        .readSinkLowPlane = 235,
        .readSinkHighPlane = 236,
        .hwxCPUSubtype = 3,
        .readTemplate = "read_h12_template",
        .readTemplateSize = 65536,
        .readTemplateSHA256 = "d877368e572f5f2fb95f4a4597ad199b2cae84e4f7d574418e3272fc045bd20b",
        .writeTemplate = "write_max_template",
        .writeTemplateSize = 81920,
        .writeTemplateSHA256 = "e42142a4703dc6f575eda8ce3b3044a77a4b35b51b22a731455c3585d188e280",
        .writeLowPlane = 91,
        .writeHighPlane = 92,
        .exactBindVectorOffset = 0x160,
        .exactWriteTemplate = "write_exact6_template",
        .exactWriteTemplateSize = 81920,
        .exactWriteTemplateSHA256 = "8c176a4379c7c7ad30558ba5452c3f1f573f7b3bb430ddff48ae14a08cc8b636",
        .zeroTemplate = "zero_h12_template",
        .zeroTemplateSize = 65536,
        .zeroTemplateSHA256 = "f2bd0dbb4838a10763c8ba381cbedc551528b7c7dc40f285e0e1fd6e2fad16dc",
        .zeroMapCount = 1,
    },
