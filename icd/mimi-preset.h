#include "math.h"

// Mimi Preset Dimensions
static const Vector2 mimiDimensionAA = {0.0f, 0.0f};
static const Vector2 mimiDimensionAB = {0.0f, 16.0f};
static const Vector2 mimiDimensionAC = {0.0f, 24.0f};
static const Vector2 mimiDimensionAD = {0.0f, 32.0f};
static const Vector2 mimiDimensionAE = {0.0f, 48.0f};
static const Vector2 mimiDimensionAF = {0.0f, 64.0f};
static const Vector2 mimiDimensionAG = {0.0f, 96.0f};
static const Vector2 mimiDimensionAH = {0.0f, 128.0f};
static const Vector2 mimiDimensionAI = {0.0f, 192.0f};
static const Vector2 mimiDimensionAJ = {0.0f, 256.0f};
static const Vector2 mimiDimensionAK = {0.0f, 384.0f};
static const Vector2 mimiDimensionAL = {0.0f, 512.0f};

static const Vector2 mimiDimensionBA = {16.0f, 0.0f};
static const Vector2 mimiDimensionBB = {16.0f, 16.0f};
static const Vector2 mimiDimensionBC = {16.0f, 24.0f};
static const Vector2 mimiDimensionBD = {16.0f, 32.0f};
static const Vector2 mimiDimensionBE = {16.0f, 48.0f};
static const Vector2 mimiDimensionBF = {16.0f, 64.0f};
static const Vector2 mimiDimensionBG = {16.0f, 96.0f};
static const Vector2 mimiDimensionBH = {16.0f, 128.0f};
static const Vector2 mimiDimensionBI = {16.0f, 192.0f};
static const Vector2 mimiDimensionBJ = {16.0f, 256.0f};
static const Vector2 mimiDimensionBK = {16.0f, 384.0f};
static const Vector2 mimiDimensionBL = {16.0f, 512.0f};

static const Vector2 mimiDimensionCA = {24.0f, 0.0f};
static const Vector2 mimiDimensionCB = {24.0f, 16.0f};
static const Vector2 mimiDimensionCC = {24.0f, 24.0f};
static const Vector2 mimiDimensionCD = {24.0f, 32.0f};
static const Vector2 mimiDimensionCE = {24.0f, 48.0f};
static const Vector2 mimiDimensionCF = {24.0f, 64.0f};
static const Vector2 mimiDimensionCG = {24.0f, 96.0f};
static const Vector2 mimiDimensionCH = {24.0f, 128.0f};
static const Vector2 mimiDimensionCI = {24.0f, 192.0f};
static const Vector2 mimiDimensionCJ = {24.0f, 256.0f};
static const Vector2 mimiDimensionCK = {24.0f, 384.0f};
static const Vector2 mimiDimensionCL = {24.0f, 512.0f};

static const Vector2 mimiDimensionDA = {32.0f, 0.0f};
static const Vector2 mimiDimensionDB = {32.0f, 16.0f};
static const Vector2 mimiDimensionDC = {32.0f, 24.0f};
static const Vector2 mimiDimensionDD = {32.0f, 32.0f};
static const Vector2 mimiDimensionDE = {32.0f, 48.0f};
static const Vector2 mimiDimensionDF = {32.0f, 64.0f};
static const Vector2 mimiDimensionDG = {32.0f, 96.0f};
static const Vector2 mimiDimensionDH = {32.0f, 128.0f};
static const Vector2 mimiDimensionDI = {32.0f, 192.0f};
static const Vector2 mimiDimensionDJ = {32.0f, 256.0f};
static const Vector2 mimiDimensionDK = {32.0f, 384.0f};
static const Vector2 mimiDimensionDL = {32.0f, 512.0f};

static const Vector2 mimiDimensionEA = {48.0f, 0.0f};
static const Vector2 mimiDimensionEB = {48.0f, 16.0f};
static const Vector2 mimiDimensionEC = {48.0f, 24.0f};
static const Vector2 mimiDimensionED = {48.0f, 32.0f};
static const Vector2 mimiDimensionEE = {48.0f, 48.0f};
static const Vector2 mimiDimensionEF = {48.0f, 64.0f};
static const Vector2 mimiDimensionEG = {48.0f, 96.0f};
static const Vector2 mimiDimensionEH = {48.0f, 128.0f};
static const Vector2 mimiDimensionEI = {48.0f, 192.0f};
static const Vector2 mimiDimensionEJ = {48.0f, 256.0f};
static const Vector2 mimiDimensionEK = {48.0f, 384.0f};
static const Vector2 mimiDimensionEL = {48.0f, 512.0f};

static const Vector2 mimiDimensionFA = {64.0f, 0.0f};
static const Vector2 mimiDimensionFB = {64.0f, 16.0f};
static const Vector2 mimiDimensionFC = {64.0f, 24.0f};
static const Vector2 mimiDimensionFD = {64.0f, 32.0f};
static const Vector2 mimiDimensionFE = {64.0f, 48.0f};
static const Vector2 mimiDimensionFF = {64.0f, 64.0f};
static const Vector2 mimiDimensionFG = {64.0f, 96.0f};
static const Vector2 mimiDimensionFH = {64.0f, 128.0f};
static const Vector2 mimiDimensionFI = {64.0f, 192.0f};
static const Vector2 mimiDimensionFJ = {64.0f, 256.0f};
static const Vector2 mimiDimensionFK = {64.0f, 384.0f};
static const Vector2 mimiDimensionFL = {64.0f, 512.0f};

static const Vector2 mimiDimensionGA = {96.0f, 0.0f};
static const Vector2 mimiDimensionGB = {96.0f, 16.0f};
static const Vector2 mimiDimensionGC = {96.0f, 24.0f};
static const Vector2 mimiDimensionGD = {96.0f, 32.0f};
static const Vector2 mimiDimensionGE = {96.0f, 48.0f};
static const Vector2 mimiDimensionGF = {96.0f, 64.0f};
static const Vector2 mimiDimensionGG = {96.0f, 96.0f};
static const Vector2 mimiDimensionGH = {96.0f, 128.0f};
static const Vector2 mimiDimensionGI = {96.0f, 192.0f};
static const Vector2 mimiDimensionGJ = {96.0f, 256.0f};
static const Vector2 mimiDimensionGK = {96.0f, 384.0f};
static const Vector2 mimiDimensionGL = {96.0f, 512.0f};

static const Vector2 mimiDimensionHA = {128.0f, 0.0f};
static const Vector2 mimiDimensionHB = {128.0f, 16.0f};
static const Vector2 mimiDimensionHC = {128.0f, 24.0f};
static const Vector2 mimiDimensionHD = {128.0f, 32.0f};
static const Vector2 mimiDimensionHE = {128.0f, 48.0f};
static const Vector2 mimiDimensionHF = {128.0f, 64.0f};
static const Vector2 mimiDimensionHG = {128.0f, 96.0f};
static const Vector2 mimiDimensionHH = {128.0f, 128.0f};
static const Vector2 mimiDimensionHI = {128.0f, 192.0f};
static const Vector2 mimiDimensionHJ = {128.0f, 256.0f};
static const Vector2 mimiDimensionHK = {128.0f, 384.0f};
static const Vector2 mimiDimensionHL = {128.0f, 512.0f};

static const Vector2 mimiDimensionIA = {192.0f, 0.0f};
static const Vector2 mimiDimensionIB = {192.0f, 16.0f};
static const Vector2 mimiDimensionIC = {192.0f, 24.0f};
static const Vector2 mimiDimensionID = {192.0f, 32.0f};
static const Vector2 mimiDimensionIE = {192.0f, 48.0f};
static const Vector2 mimiDimensionIF = {192.0f, 64.0f};
static const Vector2 mimiDimensionIG = {192.0f, 96.0f};
static const Vector2 mimiDimensionIH = {192.0f, 128.0f};
static const Vector2 mimiDimensionII = {192.0f, 192.0f};
static const Vector2 mimiDimensionIJ = {192.0f, 256.0f};
static const Vector2 mimiDimensionIK = {192.0f, 384.0f};
static const Vector2 mimiDimensionIL = {192.0f, 512.0f};

static const Vector2 mimiDimensionJA = {256.0f, 0.0f};
static const Vector2 mimiDimensionJB = {256.0f, 16.0f};
static const Vector2 mimiDimensionJC = {256.0f, 24.0f};
static const Vector2 mimiDimensionJD = {256.0f, 32.0f};
static const Vector2 mimiDimensionJE = {256.0f, 48.0f};
static const Vector2 mimiDimensionJF = {256.0f, 64.0f};
static const Vector2 mimiDimensionJG = {256.0f, 96.0f};
static const Vector2 mimiDimensionJH = {256.0f, 128.0f};
static const Vector2 mimiDimensionJI = {256.0f, 192.0f};
static const Vector2 mimiDimensionJJ = {256.0f, 256.0f};
static const Vector2 mimiDimensionJK = {256.0f, 384.0f};
static const Vector2 mimiDimensionJL = {256.0f, 512.0f};

static const Vector2 mimiDimensionKA = {384.0f, 0.0f};
static const Vector2 mimiDimensionKB = {384.0f, 16.0f};
static const Vector2 mimiDimensionKC = {384.0f, 24.0f};
static const Vector2 mimiDimensionKD = {384.0f, 32.0f};
static const Vector2 mimiDimensionKE = {384.0f, 48.0f};
static const Vector2 mimiDimensionKF = {384.0f, 64.0f};
static const Vector2 mimiDimensionKG = {384.0f, 96.0f};
static const Vector2 mimiDimensionKH = {384.0f, 128.0f};
static const Vector2 mimiDimensionKI = {384.0f, 192.0f};
static const Vector2 mimiDimensionKJ = {384.0f, 256.0f};
static const Vector2 mimiDimensionKK = {384.0f, 384.0f};
static const Vector2 mimiDimensionKL = {384.0f, 512.0f};

static const Vector2 mimiDimensionLA = {512.0f, 0.0f};
static const Vector2 mimiDimensionLB = {512.0f, 16.0f};
static const Vector2 mimiDimensionLC = {512.0f, 24.0f};
static const Vector2 mimiDimensionLD = {512.0f, 32.0f};
static const Vector2 mimiDimensionLE = {512.0f, 48.0f};
static const Vector2 mimiDimensionLF = {512.0f, 64.0f};
static const Vector2 mimiDimensionLG = {512.0f, 96.0f};
static const Vector2 mimiDimensionLH = {512.0f, 128.0f};
static const Vector2 mimiDimensionLI = {512.0f, 192.0f};
static const Vector2 mimiDimensionLJ = {512.0f, 256.0f};
static const Vector2 mimiDimensionLK = {512.0f, 384.0f};
static const Vector2 mimiDimensionLL = {512.0f, 512.0f};

// Mimi Preset Alignments
static const Vector2 mimiAlignmentAA = {1.0f, 1.0f};
static const Vector2 mimiAlignmentAC = {1.0f, 0.5f};
static const Vector2 mimiAlignmentAB = {1.0f, 0.0f};

static const Vector2 mimiAlignmentCA = {0.5f, 1.0f};
static const Vector2 mimiAlignmentCC = {0.5f, 0.5f};
static const Vector2 mimiAlignmentCB = {0.5f, 0.0f};

static const Vector2 mimiAlignmentBA = {0.0f, 1.0f};
static const Vector2 mimiAlignmentBB = {0.0f, 0.0f};
static const Vector2 mimiAlignmentBC = {0.0f, 0.5f};
