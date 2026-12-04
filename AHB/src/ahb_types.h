// AHB transfer types
enum HTRANS : unsigned int {
    IDLE   = 0b00,
    BUSY   = 0b01,
    NONSEQ = 0b10,
    SEQ    = 0b11
};

// AHB response types
enum HRESP : unsigned int {
    OKAY  = 0,
    ERROR = 1
};

// AHB transfer sizes
enum HSIZE : unsigned int {
    BYTE     = 0b000,
    HALFWORD = 0b001,
    WORD     = 0b010
};

// AHB burst types
enum HBURST : unsigned int {
    SINGLE = 0b000,
    INCR   = 0b001,
    WRAP4  = 0b010,
    INCR4  = 0b011
};
