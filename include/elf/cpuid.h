#ifndef CPUID_H
#define CPUID_H

typedef struct {
  U32 a, b, c, d;
} CPUID;

static inline CPUID CPU_CPUID(U32 leaf, U32 subleaf) {
  CPUID cpuid;
  asm volatile(
      "cpuid"
      : "=a"(cpuid.a),
        "=b"(cpuid.b),
        "=c"(cpuid.c),
        "=d"(cpuid.d)
      : "a"(leaf),
        "c"(subleaf)
      : "memory"
      );
  return cpuid;
}

static inline B CPU_HasRDTSC() {
  CPUID cpuid = CPU_CPUID(0x00000000, 0);

  if (cpuid.a < 1)
    return 0;

  cpuid = CPU_CPUID(0x00000001, 0);

  return (cpuid.d & (1u << 4)) != 0;
}

static inline B CPU_HasRDTSCP() {
  CPUID cpuid = CPU_CPUID(0x80000000, 0);
  if (cpuid.a < 0x80000001)
    return 0;

  cpuid = CPU_CPUID(0x80000001, 0);
  return (cpuid.d & (1u << 27)) != 0;
}

static inline B CPU_HasInvariantTSC()
{
  CPUID cpuid = CPU_CPUID(0x80000000, 0);

  if (cpuid.a < 0x80000007)
    return 0;

  cpuid = CPU_CPUID(0x80000007, 0);

  return (cpuid.d & (1u << 8)) != 0;
}

#endif //CPUID_H

