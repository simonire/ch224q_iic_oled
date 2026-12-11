#ifndef __PD_PROT__
#define __PD_PROT__



typedef struct {
    union {
        uint16_t Data;
        struct {
            uint16_t MsgType:5;
            uint16_t PortDataRole:1;
            uint16_t SpecRevision:2;
            uint16_t PortPwrRole:1;
            uint16_t MsgID:3;
            uint16_t NDO:3;
            uint16_t Extended:1;
        };
    };
} st_Prot_Header;


typedef struct {
    union {
        uint16_t Data;
        struct {
            uint16_t DataSize:9;
            uint16_t Reserved:1;
            uint16_t RequestChunk:1;
            uint16_t ChunkNumber:4;
            uint16_t Chunked:1;
        };
    };
} st_Extended_Header;

typedef struct {
	union {
		uint32_t Data;
		struct {
			uint32_t MaxCurrent:10;
			uint32_t Voltage:10;
			uint32_t PeakCurrent:2;
			uint32_t Reserved:1;
			uint32_t EPRMode:1;
			uint32_t UnchunkedExtended:1;
			uint32_t DualRoleData:1;
			uint32_t USBComm:1;
			uint32_t UnconstrainedPower:1;
			uint32_t USBSuspend:1;
			uint32_t DualRolePower:1;
			uint32_t FixedSupply:2;
		};
	};
} st_PD_SrcCap_Fixed;

//*PPS
typedef struct {
	union {
		uint32_t Data;
		struct {
			uint32_t MaxCurrent:7;
			uint32_t Reserved0:1;
			uint32_t MinVoltage:8;
			uint32_t Reserved1:1;
			uint32_t MaxVoltage:8;
			uint32_t Reserved2:2;
			uint32_t PowerLimited:1;
			uint32_t PPS:2;
			uint32_t APDO:2;
		};
	};
} st_PD_SrcCap_Pps;

typedef struct {    
	union {        
		uint32_t Data;        
		struct {            
			uint32_t W:8;            
			uint32_t MinVoltAVS:8;            
			uint32_t Reserved4:1;            
			uint32_t MaxVoltAVS:9;            
			uint32_t PeakCurrenAVS:2;            
			uint32_t AVS:2;            
			uint32_t FixedSupply:2;        
		};    
	};
} st_SrcCap_AVS;


#endif