# ns-3 Port: MANET custom routing with steady-state mobility

This folder ports your Python prototype (`manet_06.py`) into an ns-3-compatible C++ layout.

## What is included

- `manet-ai-routing-protocol.{h,cc}`: custom routing protocol class (`ManetAiRoutingProtocol`).
- `manet-ai-routing-helper.{h,cc}`: helper to install the protocol in `InternetStackHelper`.
- `examples/manet-ai-ping.cc`: runnable MANET scenario using:
  - ad-hoc Wi-Fi,
  - `SteadyStateRandomWaypointMobilityModel`,
  - ns-3 `V4PingHelper` to verify end-to-end connectivity.

## Why AODV delegation is used

Your Python design has learned/fused next-hop selection logic. In ns-3, a complete multi-hop routing protocol must also implement robust route discovery/maintenance.

To ensure ping works right now, this first port delegates route discovery and forwarding to `ns3::aodv::RoutingProtocol` internally, while preserving explicit fusion-weight knobs (`Alpha/Beta/Gamma/Delta`) and protocol extension points.

This gives a working baseline that is easy to evolve into a fully native MANET-AI scorer.

## Exactly where to place files in ns-3

Assuming an ns-3 CMake tree (ns-3.36+), copy files like this:

- `ns3-port/manet-ai-routing-protocol.h` -> `src/internet/model/manet-ai-routing-protocol.h`
- `ns3-port/manet-ai-routing-protocol.cc` -> `src/internet/model/manet-ai-routing-protocol.cc`
- `ns3-port/manet-ai-routing-helper.h` -> `src/internet/helper/manet-ai-routing-helper.h`
- `ns3-port/manet-ai-routing-helper.cc` -> `src/internet/helper/manet-ai-routing-helper.cc`
- `ns3-port/examples/manet-ai-ping.cc` -> `scratch/manet-ai-ping.cc`

Then update `src/internet/CMakeLists.txt` so internet module builds and exports the new files. Add:

- `model/manet-ai-routing-protocol.cc` to the internet module source list.
- `helper/manet-ai-routing-helper.cc` to the internet module source list.
- `model/manet-ai-routing-protocol.h` and `helper/manet-ai-routing-helper.h` to the internet module public headers list.

After that, configure/build ns-3 and run:

```bash
./ns3 run scratch/manet-ai-ping
```

If you use older waf-based ns-3, add the same files to the equivalent source/header lists in `src/internet/wscript`.

Optional parameters:

```bash
./ns3 run "scratch/manet-ai-ping --nNodes=100 --simTime=200"
```

## Mapping from Python prototype

- **Fusion weights** (`alpha/beta/gamma/delta`) -> ns-3 attributes (`Alpha/Beta/Gamma/Delta`).
- **Mobility** -> `SteadyStateRandomWaypointMobilityModel`.
- **Ping utility check** -> `V4PingHelper` in the provided example.

## Next extension points

To fully replicate your custom scorer in ns-3:

- Implement a per-neighbor score table in `RouteOutput`.
- Feed score inputs from ns-3 traces (link success, queue occupancy, delay estimates, residual energy).
- Use these scores to bias or override candidate next hops before delegating/falling back.
