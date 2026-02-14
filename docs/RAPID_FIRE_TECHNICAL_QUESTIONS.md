# Rapid-Fire Technical Questions - Senior AUTOSAR Developer

## 🎯 Format: Question → Immediate Answer (No hesitation!)

These typically come rapid-fire after you solve a scenario. Practice answering in under 30 seconds each.

---

## AUTOSAR Architecture

**Q: What's the difference between BSW and SWC?**
> BSW (Basic Software) provides standardized services like COM, OS, memory. SWC (Software Component) is application logic. BSW is ECU-specific, SWC is portable. Communication happens through RTE.

**Q: Explain RTE in one sentence.**
> Runtime Environment provides inter-component communication abstraction, hiding BSW complexity from application through Rte_Write/Rte_Read APIs.

**Q: What's the purpose of ECU Abstraction Layer?**
> Provides hardware-independent interface to upper layers. Example: CanIf abstracts different CAN controllers, making BSW portable across MCUs.

**Q: When would you use CDD instead of normal AUTOSAR BSW?**
> Time-critical operations (<100μs), non-standard hardware (custom ASICs), ASIL decomposition needing independent modules. Example: Battery contactor emergency disconnect.

**Q: What's AUTOSAR Adaptive vs Classic?**
> Classic: Static configuration, safety-critical ECUs, OSEK/VDX OS. Adaptive: Dynamic services, high-performance ECUs (ADAS), POSIX OS, uses SOA (Service-Oriented Architecture).

**Q: What files are generated from ARXML?**
> RTE interfaces (Rte.h, Rte_TypeDefs.h), BSW configuration (Com_Cfg.c, CanIf_Cfg.c), OS configuration, memory mapping, communication matrix.

---

## CAN & Communication

**Q: Maximum CAN frame size?**
> Classical CAN: 8 bytes. CAN-FD: 64 bytes. Extended ID: 29 bits. Standard ID: 11 bits.

**Q: What's CAN arbitration?**
> Non-destructive bitwise arbitration. Lower ID wins (0 dominant, 1 recessive). During collision, node transmitting 1 while seeing 0 backs off immediately.

**Q: Explain CAN bus-off condition.**
> When Transmit Error Counter exceeds 255. Caused by repeated transmission failures. Node disconnects from bus until reset. Indicates serious hardware or network issue.

**Q: What's the difference between CAN error passive and error active?**
> Active: TEC/REC < 128, can send active error flags. Passive: TEC/REC 128-255, sends passive error flags (doesn't disrupt bus). Bus-off: TEC > 255.

**Q: What's CanTp used for?**
> CAN Transport Protocol (ISO 15765-2). Segments messages >8 bytes into multiple frames: First Frame (FF), Consecutive Frame (CF), Flow Control (FC).

**Q: Explain N_As, N_Bs, N_Cs timeouts.**
> N_As: Sender timeout for sending frames (1000ms). N_Bs: Receiver timeout for sending FC (150ms). N_Cs: Sender timeout between consecutive frames (1000ms).

**Q: What's Single Frame format in CanTp?**
> [0x0N][Data 1-7 bytes] where N is data length. Used for messages ≤7 bytes. No segmentation needed.

**Q: How does COM module differ from CanTp?**
> COM: Signal-oriented (pack/unpack individual signals). CanTp: PDU-oriented (transport large messages). COM uses CanTp for messages >8 bytes.

---

## Diagnostics (UDS)

**Q: Most common UDS services?**
> 0x10 (Session Control), 0x22 (Read Data), 0x2E (Write Data), 0x27 (Security Access), 0x3E (Tester Present), 0x19 (Read DTC), 0x14 (Clear DTC).

**Q: What's seed-key authentication in UDS?**
> Server sends random seed (0x27 0x01). Client computes key using secret algorithm (typically XOR or AES). Server verifies key (0x27 0x02). Grants security level access.

**Q: What's negative response 0x78 mean?**
> Request Correctly Received - Response Pending. Server is processing, needs more time. Sent every 5 seconds to prevent client timeout.

**Q: DTC status byte - what's bit 0?**
> Bit 0: testFailed. Bit 3: confirmedDTC. Bit 6: testNotCompletedThisOperationCycle. Per ISO 14229-1.

**Q: What's the difference between 0x19 01 and 0x19 02?**
> 0x19 01: Report number of DTCs by status mask. 0x19 02: Report DTC by status mask (actual DTC codes). 0x19 04: Report DTC snapshot.

---

## Safety (ISO 26262)

**Q: What's ASIL decomposition?**
> Splitting safety requirement into redundant elements with lower ASIL. Example: ASIL-D split into two ASIL-B(D) elements. Both must fail for hazard.

**Q: Define PMHF.**
> Probabilistic Metric for random Hardware Failures. Target: ASIL-D <10 FIT, ASIL-C <100 FIT. FIT = Failures In Time (per 10^9 hours).

**Q: What's MC/DC coverage?**
> Modified Condition/Decision Coverage. Each condition independently affects decision outcome. Required for ASIL-C/D. Example: if (A && B), test (T,F)→F and (T,T)→T.

**Q: Freedom from interference - how to achieve?**
> Memory protection (MPU), time protection (WCET budgets), spatial protection (separate partitions), ASIL-qualified compiler, diverse redundancy.

**Q: What's a safety mechanism?**
> Technical solution to detect/control faults. Examples: Watchdog (CPU monitoring), Dual-core lockstep (CPU redundancy), ECC (memory), CRC (communication).

**Q: ASIL-D software requirements?**
> 100% statement coverage, 100% branch coverage, MC/DC, no recursion, no malloc, formal verification, diverse redundancy, independent safety assessment.

---

## Real-Time & RTOS

**Q: What's priority inversion?**
> High-priority task blocked by low-priority task holding mutex. Medium-priority task preempts low, delaying high indefinitely. Solution: Priority inheritance.

**Q: Explain rate monotonic scheduling.**
> Fixed-priority algorithm. Shorter period = higher priority. Optimal for fixed-priority systems. Schedulable if U = Σ(Ci/Ti) ≤ n(2^(1/n)-1).

**Q: What's WCET?**
> Worst-Case Execution Time. Maximum time function can take. Measured via: static analysis, measurement, hybrid. Critical for real-time scheduling.

**Q: Deadline monotonic vs rate monotonic?**
> Rate monotonic: Priority by period. Deadline monotonic: Priority by relative deadline. DM handles tasks where deadline ≠ period.

**Q: What's jitter?**
> Variation in task execution time or arrival time. Causes: ISR preemption, cache misses, bus contention. Reduced by: priority tuning, memory alignment.

**Q: Stack vs heap - why no heap in automotive?**
> Heap: Non-deterministic malloc() timing, fragmentation, memory leaks. Automotive requires determinism. Use static allocation or fixed memory pools.

---

## Memory & Performance

**Q: What's struct padding?**
> Compiler adds bytes to align members. uint32_t must be 4-byte aligned. Can waste memory. Solution: Reorder by size or use `__attribute__((packed))`.

**Q: When to use volatile?**
> Memory-mapped I/O, variables modified by ISR, DMA buffers, shared with hardware. Prevents compiler optimization (caching in registers).

**Q: Volatile vs atomic?**
> Volatile: Prevents compiler optimization, NOT thread-safe. Atomic: Thread-safe read-modify-write operations. Use atomic for shared variables.

**Q: What's restrict keyword?**
> Promises pointer doesn't alias other pointers. Enables compiler vectorization (SIMD). Example: `void func(float* restrict a, float* restrict b)`.

**Q: Cache coherency - what's the issue?**
> DMA writes to RAM bypass cache. CPU reads stale cached data. Solution: Cache invalidate before read, cache flush after write.

**Q: Flash vs RAM - why const matters?**
> `const` data goes to Flash (.rodata section), saving RAM. Flash read-only, non-volatile. RAM read-write, volatile. Lookup tables should be const.

---

## Debugging & Tools

**Q: How to debug HardFault?**
> Read fault registers: CFSR (Configurable Fault Status), HFSR (HardFault), MMFAR (address). Common causes: Unaligned access, null pointer, stack overflow, privilege violation.

**Q: What's SWD vs JTAG?**
> SWD (Serial Wire Debug): 2-pin (SWDIO, SWCLK), ARM-specific, faster. JTAG: 4-pin (TDI, TDO, TCK, TMS), multi-vendor standard. SWD preferred for space-constrained designs.

**Q: What's a watch dog timer?**
> Hardware timer requiring periodic refresh. If not refreshed (software crash), triggers reset. Prevents infinite loops. Automotive: Question-answer watchdog for ASIL-D.

**Q: How to measure stack usage?**
> Method 1: Fill stack with pattern (0xDEADBEEF), check how much is overwritten. Method 2: Compile with `-fstack-usage`, check .su files. Method 3: Hardware stack pointer monitoring.

**Q: What's ETM/ITM on Cortex-M?**
> ETM (Embedded Trace Macrocell): Non-intrusive trace of program execution. ITM (Instrumentation Trace): Printf-style debugging without UART overhead. Both use SWO pin.

---

## Motor Control

**Q: What's FOC?**
> Field-Oriented Control. Controls PMSM by treating as DC motor. Clarke transform (abc→αβ), Park transform (αβ→dq), control Iq (torque), Id (flux).

**Q: Why SVPWM better than SPWM?**
> Space Vector PWM: 15% more DC bus utilization (Vmax = 0.577*Vdc). Lower harmonics. Uses zero vectors efficiently. Industry standard for EV/HVAC.

**Q: What's Clarke transformation?**
> Converts 3-phase (Ia, Ib, Ic) to 2-phase orthogonal (α, β). Formula: α = Ia, β = (Ia + 2*Ib)/√3. Simplifies math from 3D to 2D.

**Q: What's Park transformation?**
> Rotates stationary αβ frame to rotating dq frame (aligned with rotor). Uses rotor angle θ. Result: DC values instead of AC, easier to control with PI.

**Q: What's dead-time in PWM?**
> Delay between turning off high-side and turning on low-side IGBT (and vice versa). Prevents shoot-through (short circuit). Typically 1-2μs. Causes voltage distortion.

**Q: Resolver vs encoder?**
> Resolver: Analog (sine/cos), robust, no absolute position. Encoder: Digital, precise, can be absolute. Resolver better for harsh environments (EV motors).

---

## Battery Management

**Q: What's SOC estimation methods?**
> Coulomb counting (integrate current), voltage-based (OCV lookup), Kalman filter (model-based), impedance spectroscopy. Best: Hybrid approach.

**Q: What's cell balancing?**
> Passive: Discharge high cells through resistor (wastes energy). Active: Transfer energy from high to low cells (efficient but complex).

**Q: Battery contactor precharge - why needed?**
> DC bus capacitors act as short circuit at power-up. Inrush current can weld contactors. Precharge through resistor limits current to safe level (<10A).

**Q: What's isolation monitoring?**
> Measures resistance between HV+ and chassis, HV- and chassis. Target: >100kΩ per volt (>40MΩ for 400V pack). Detects insulation degradation before shock hazard.

**Q: Thermal runaway - what's the cascade?**
> Internal short → heat → electrolyte boiling → pressure → vent → oxygen + fuel → fire → adjacent cells heat → cascade failure. Prevention: Cell spacing, cooling, monitoring.

---

## MISRA-C Rules

**Q: Top 5 critical MISRA rules?**
> 21.3 (no malloc), 17.2 (no recursion), 11.3 (no pointer cast), 14.4 (boolean conditions), 10.1 (no implicit conversions).

**Q: Why no recursion (Rule 17.2)?**
> Stack depth unbounded. WCET unpredictable. Stack overflow risk. Safety-critical systems need determinism. Use iteration or fixed-depth recursion with proof.

**Q: What's deviation process?**
> Document why rule violated, risk analysis, alternative measures, approval by safety manager. Store in deviation log. Examples: malloc for initialization only (before scheduler starts).

---

## Build & Configuration

**Q: What's a linker script?**
> Defines memory layout: Flash/RAM addresses, section placement (.text, .data, .bss), stack/heap sizes, startup code location. Example: STM32F4 has 512KB Flash @ 0x08000000.

**Q: What's .text, .data, .bss, .rodata?**
> .text: Code (Flash). .data: Initialized globals (copied Flash→RAM at startup). .bss: Uninitialized globals (zeroed at startup). .rodata: Const data (Flash).

**Q: Difference between -O2 and -O3?**
> -O2: Optimize for speed without increasing size much. -O3: Aggressive (loop unrolling, vectorization) may increase code size. -Os: Optimize for size.

**Q: What's -fstack-protector?**
> Inserts canary value before return address on stack. Checks on function exit. Detects buffer overflow. `-fstack-protector-all` for all functions.

**Q: What's position-independent code (PIC)?**
> Code that can run at any address. Uses relative addressing. Required for shared libraries. Bootloader context: PIC allows code relocation.

---

## Testing

**Q: HIL vs SIL vs MIL?**
> MIL (Model-in-Loop): Test Simulink model. SIL (Software-in-Loop): Test generated C code. HIL (Hardware-in-Loop): Test on real ECU with simulated sensors/actuators.

**Q: What's fault injection testing?**
> Deliberately introduce faults (sensor disconnect, power glitch, communication loss) to verify error handling. Required for ASIL-C/D certification.

**Q: Code coverage types?**
> Statement: Every line executed. Branch: Every if/else path. Condition: Every boolean condition. MC/DC: Each condition independently affects outcome.

**Q: What's regression testing?**
> Re-run all tests after code change to ensure no new defects introduced. Automated in CI/CD pipeline. Critical for safety-critical software.

---

## Quick Calculations (Be Ready!)

**Q: How many cells for 400V battery pack?**
> Nominal cell: 3.7V. 400V / 3.7V = 108 cells (108S configuration). Practical: 96S (355V) or 108S (400V) common.

**Q: CAN bus load calculation.**
> Formula: Load = Σ(Frame_bits × Frequency) / Bitrate. Example: 10 messages, 128 bits each, 100Hz → (10 × 128 × 100) / 500000 = 25.6% load.

**Q: PWM frequency for 20kHz motor control.**
> Timer clock: 168MHz. Period: 168MHz / 20kHz = 8400 counts. Duty cycle resolution: 8400 steps = 0.012% per step.

**Q: Stack size for 10 nested function calls.**
> Assume average 200 bytes per frame (locals + return address). 10 × 200 = 2KB. Add ISR overhead (1KB). Add margin (2x). Total: 6-8KB stack.

**Q: Flash size for 3000 lines of C code.**
> Rule of thumb: ~20 bytes per line of C (varies with optimization). 3000 × 20 = 60KB Flash. With -Os: ~40KB. With -O3: ~80KB.

---

## Communication Protocols

**Q: SPI vs I2C vs UART?**
> SPI: Fast (50MHz), 4-wire, master-slave. I2C: Slow (400kHz), 2-wire, multi-master. UART: Point-to-point, 2-wire, asynchronous. CAN: Multi-master, differential, error detection.

**Q: What's LIN bus?**
> Local Interconnect Network. Single-wire, 20kbps, master-slave. Used for non-critical body functions (windows, mirrors). Cheaper than CAN.

**Q: FlexRay vs CAN?**
> FlexRay: 10Mbps, time-triggered, deterministic, dual-channel. CAN: 1Mbps, event-triggered, priority-based. FlexRay for X-by-wire (steer, brake), CAN for everything else.

**Q: Ethernet in automotive (100BASE-T1)?**
> 100Mbps over single twisted pair. Used for cameras, ADAS, infotainment. SOME/IP protocol for service discovery. Replacing FlexRay in next-gen vehicles.

---

## Bonus: The Curveball Question

**Q: If you could change one thing about AUTOSAR, what would it be?**
> *Good Answer:* "Simplify configuration complexity. Current ARXML/tool ecosystem has steep learning curve. More pythonic code generation or standardized lightweight profiles would accelerate development without sacrificing safety."

**Q: How do you stay current with automotive technology?**
> *Good Answer:* "I follow SAE standards updates, attend embedded systems conferences (ESC), contribute to open-source AUTOSAR implementations, and participate in ISO 26262 working groups. Recently explored AUTOSAR Adaptive for ADAS applications."

**Q: Describe a time you found a critical bug right before release.**
> *Use your real example, or:* "Week before production, discovered race condition in contactor control during power-on-reset. Two tasks initialized simultaneously, both writing to contactor GPIO. Added mutex and startup sequencing. Caught by stress testing with oscilloscope triggering on contactor glitches."

---

## Practice These Out Loud!

**Weekend Drill:**
- Have someone rapid-fire ask 20 random questions
- Answer each in <30 seconds
- Explain as if interviewer has no context
- Use analogies when helpful
- Sound confident, not arrogant

**Monday Morning:**
- Review this document one final time
- Focus on areas you hesitated on
- Practice your opening statement
- Get ready to impress!

**You've got this! 🚀**
