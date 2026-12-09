# Radio Scheduling - OMNeT++

CAD project: **A Scheduling Model for a Radio System with Location Dependent Errors**

Developed using OMNeT++ 6.4.0, based on the professor's starter code.

## Project Overview

We simulate a radio system where a scheduler distributes a limited number of radio blocks between users. The goal is to observe how different network loads, user weights and connection problems affect packet delay.

### Main Components

| Module | Description |
| --- | --- |
| `Source` | Generates packets using exponentially distributed interarrival times. |
| `MyQ` | Stores packets in each user's queue and transmits them when blocks are allocated. |
| `Scheduler` | Allocates radio blocks using Weighted Round Robin (WRR). |
| `Sink` | Receives packets and calculates their average delay for each user. |

Each user reports its queue length to the scheduler. The scheduler uses this information to decide how many blocks to allocate during the next scheduling cycle. The allocated blocks are sent to the user as a scheduling command, and the user transmits the corresponding number of packets to the sink.

## Current Implementation

| Parameter | Value |
| --- | --- |
| Number of users | 3 |
| Available radio blocks per cycle | 10 |
| Scheduling period | 1 ms |
| User weights | 1, 2, 3 |
| Simulation time | 105 ms |
| Packet size | 1 radio block |
| Packet arrival distribution | Exponential |
| Scheduling algorithm | Weighted Round Robin (WRR) |

### Weighted Round Robin (WRR)

The scheduler allocates blocks based on user weights and queue lengths. Users with higher weights can receive more blocks during each WRR round.

The allocation continues while there are available blocks and eligible users with packets waiting in their queues. A user cannot receive more blocks than the number of packets in its queue. If there are not enough packets, some radio blocks remain unused.

The weights represent relative allocation opportunities, not a guaranteed number of blocks in every scheduling cycle.

### Bad Radio Connection

User 1 has a simulated bad connection between 20 ms (inclusive) and 40 ms (exclusive).

During this interval:
- User 1 receives 0 blocks and its packets remain in the queue.
- The other users can share the available blocks.
- Starting at 40 ms, User 1 can receive blocks again.

The connection problem is currently represented by a fixed time interval, not a distance-based error probability.

### LAG and Recovery

We calculate two allocations during each scheduling cycle:
- `idealBlocks` - allocation assuming all users have a good connection.
- `NrBlocks` - actual allocation considering connection availability and adjusted weights.

LAG represents the accumulated difference between these allocations:

```cpp
lag[i] += idealBlocks[i] - NrBlocks[i];
```

When a user has positive LAG and a working connection, its WRR weight is temporarily increased to help compensate for missed service. We initially used a bonus of 1 and experimented with a bonus of 3. The current bonus should be checked in `Scheduler.cc`.

#### Current Problem with LAG

Both the ideal and actual allocations currently use the same real queue lengths. During the connection outage, packets that remain in the real queue can be counted again in subsequent ideal allocations.

After the connection is restored, the user can transmit all its remaining packets, but the LAG value may still be positive. For example, if both allocations are 4 blocks, the LAG does not change:

```cpp
lag[i] += 4 - 4;
```

In one of our 50% load tests, User 1's queue became empty while its LAG was still 129.

Increasing the weight bonus alone does not necessarily solve this problem. We need to clarify whether the ideal model should maintain separate virtual queues to represent a system without connection errors. The current recovery mechanism is implemented but not fully validated.

## Network Load

Network load represents the average generated traffic relative to the maximum radio system capacity.

For one block per packet and identical mean interarrival times for all users:

```text
NetworkLoad = (NrUsers * SchedulingPeriod) / (SendingTime * NrOfChannels)
SendingTime = (NrUsers * SchedulingPeriod) / (NetworkLoad * NrOfChannels)
```

`NetworkLoad` is expressed as a fraction in the formula (for example, 0.5 for 50%). `SendingTime` is the mean time between packet arrivals for each user, not the transmission duration of a packet.

The five configurations are defined in `omnetpp.ini`:

| Configuration | Network Load | Mean Interarrival Time |
| --- | ---: | ---: |
| Load30 | 30% | 1 ms |
| Load50 | 50% | 0.6 ms |
| Load70 | 70% | 0.428571 ms |
| Load90 | 90% | 0.333333 ms |
| Load95 | 95% | 0.315789 ms |

Packet arrivals are generated using `exponential(sendingTime)`. The first packet is generated at the start of the simulation; subsequent arrivals use the exponential distribution.

## Statistics

The `Sink` calculates the lifetime of every received packet:

```cpp
simtime_t lifetime = simTime() - msg->getCreationTime();
```

The source user is identified using `msg->arrivedOn("rxPackets", i)`. The sink stores the total delay and number of received packets separately for each user.

At the end of the simulation, `finish()` calculates:

```text
Average Delay = Total Delay / Number of Received Packets
```

The results are displayed in the console and saved in milliseconds using `recordScalar()`. OMNeT++ generates `.sca` files containing `AverageDelay_User0`, `AverageDelay_User1` and `AverageDelay_User2`.

## Test Results

All five configurations were tested with a simulation time of 105 ms.

| Network Load | User 0 (w=1) | User 1 (w=2) | User 2 (w=3) |
| ---: | ---: | ---: | ---: |
| 30% | 0.490 | 3.394 | 0.491 |
| 50% | 0.564 | 3.494 | 0.517 |
| 70% | 0.624 | 2.932 | 0.571 |
| 90% | 3.114 | 5.122 | 0.738 |
| 95% | 6.222 | 5.361 | 1.005 |

All delay values are in milliseconds.

![Average Delay vs Network Load](average_delay.png)

### Observations

- At low network loads, User 0 and User 2 have an average delay close to 0.5 ms. This is expected when packets arrive randomly and can be transmitted at the next 1 ms scheduling cycle.
- User 1 has a higher delay at low loads because packets accumulate during the connection outage.
- At higher loads, User 0 experiences a significant increase in delay, while User 2 has a lower delay. This is consistent with their different WRR weights, although other scheduling effects may also contribute.
- At 95% load, User 0 has a higher measured average delay than User 1.

These are preliminary results from one short simulation per load. The average only includes packets received by the sink, not packets still waiting in queues at the end of the simulation.

## How to Run

1. Open the project in OMNeT++ 6.4.0 and build it.
2. Select one of the five configurations from `omnetpp.ini`.
3. Run the simulation until it finishes normally.
4. Repeat for all five configurations.
5. Check the `results` folder for the generated `.sca` files.

### Generate the Graph

The Python script `plot_results.py` reads the five scalar files, extracts the average delay for each user and generates the graph using Matplotlib.

From the project directory, install Matplotlib if needed:

```bash
pip install matplotlib
```

Run the script:

```bash
python plot_results.py
```

The script expects files named `Load30-#0.sca`, `Load50-#0.sca`, `Load70-#0.sca`, `Load90-#0.sca` and `Load95-#0.sca` in the `results` folder. It saves the graph as `average_delay.png`.

The graph annotations describe the current simulation settings and should be updated if those settings change.

## What Is Left To Do

- Clarify and validate the LAG calculation and recovery mechanism.
- Decide whether separate virtual queues are needed for the ideal allocation.
- Move remaining hardcoded parameters into `omnetpp.ini` and improve support for a configurable number of users if required.
- Establish the final simulation duration and whether connection outages should repeat during longer simulations.
- Compare normal WRR with adaptive WRR if required.
- Run longer simulations with multiple random seeds and add further statistics if required.
- Perform final testing and update the documentation.

## Notes

The project currently runs and generates average delay statistics and graphs for all five network loads. The basic scheduling model is functional, but the LAG recovery mechanism and the final statistical results still need to be validated.
