

# PintOS MLFQS Scheduler Implementation

## Overview

This project implements the **Multi-Level Feedback Queue Scheduler (MLFQS)** in PintOS, an instructional operating system. The scheduler dynamically computes thread priorities based on runtime behavior, enabling adaptive and fair CPU scheduling without relying on manually assigned priorities.

The implementation combines operating system concepts with mathematical modeling and low-level systems programming.

## Key Features

- Adaptive CPU scheduling using **Multi-Level Feedback Queue Scheduler (MLFQS)**
- Fixed-point arithmetic (**Q17.14 format**) for kernel-level computations
- **Exponentially Weighted Moving Average (EWMA)** for system load tracking
- Dynamic priority recalculation and preemptive scheduling
- Efficient thread management with priority-based ready queue ordering

## Core Scheduling Model

**Load Average:** `load_avg = (59/60) * load_avg + (1/60) * ready_threads`

**Recent CPU:** `recent_cpu = (2 * load_avg / (2 * load_avg + 1)) * recent_cpu + nice`

**Priority:** `priority = PRI_MAX - (recent_cpu / 4) - (2 * nice)`

The computed priority is clamped within system-defined bounds.

## Implementation Details

- All real-number computations are implemented using fixed-point arithmetic due to the absence of floating-point support in kernel mode.
- Scheduler updates occur at multiple granularities:
  - Every tick: increment `recent_cpu` of the running thread
  - Every second: update `load_avg` and recompute `recent_cpu` for all threads
  - Every 4 ticks: recalculate priorities and reorder the ready queue
- The ready queue is maintained in descending priority order to ensure correct scheduling decisions.
- Preemption is triggered when a higher-priority thread becomes available.

## System Design Considerations

- EWMA enables efficient and memory-optimal tracking of system behavior.
- The scheduler adapts dynamically to system load, balancing fairness and responsiveness.
- Priority donation is disabled under MLFQS to ensure scheduler-controlled priority management.
- Fixed-point arithmetic ensures precision while maintaining kernel safety.

## Project Structure

- `threads/` — Scheduler implementation
- `tests/` — Test cases and validation
- `devices/` — Hardware interaction modules
- `userprog/` — User program support
- `vm/` — Virtual memory subsystem
- `docs/` — Project report and presentation

## Learning Outcomes

- Practical understanding of CPU scheduling algorithms
- Implementation of kernel-level data structures and algorithms
- Application of mathematical models in operating system design
- Handling precision constraints using fixed-point arithmetic

## Authors

- Devarishi Chaudhary
- Yashasvi Mahawar
