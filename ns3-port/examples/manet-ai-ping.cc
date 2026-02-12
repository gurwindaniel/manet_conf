#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/wifi-module.h"

#include "ns3/manet-ai-routing-helper.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("ManetAiPingExample");

int
main(int argc, char* argv[])
{
  uint32_t nNodes = 50;
  double simTime = 120.0;
  double area = 1000.0;

  CommandLine cmd(__FILE__);
  cmd.AddValue("nNodes", "Number of MANET nodes", nNodes);
  cmd.AddValue("simTime", "Simulation time (s)", simTime);
  cmd.Parse(argc, argv);

  NodeContainer nodes;
  nodes.Create(nNodes);

  WifiHelper wifi;
  wifi.SetStandard(WIFI_STANDARD_80211g);

  YansWifiChannelHelper channel = YansWifiChannelHelper::Default();
  YansWifiPhyHelper phy;
  phy.SetChannel(channel.Create());

  WifiMacHelper mac;
  mac.SetType("ns3::AdhocWifiMac");

  NetDeviceContainer devices = wifi.Install(phy, mac, nodes);

  Ptr<UniformRandomVariable> speed = CreateObject<UniformRandomVariable>();
  speed->SetAttribute("Min", DoubleValue(10.0));
  speed->SetAttribute("Max", DoubleValue(18.0));

  Ptr<UniformRandomVariable> pause = CreateObject<UniformRandomVariable>();
  pause->SetAttribute("Min", DoubleValue(0.0));
  pause->SetAttribute("Max", DoubleValue(1.0));

  MobilityHelper mobility;
  mobility.SetPositionAllocator("ns3::RandomRectanglePositionAllocator",
                                "X",
                                StringValue("ns3::UniformRandomVariable[Min=0.0|Max=1000.0]"),
                                "Y",
                                StringValue("ns3::UniformRandomVariable[Min=0.0|Max=1000.0]"));

  mobility.SetMobilityModel("ns3::SteadyStateRandomWaypointMobilityModel",
                            "MinSpeed",
                            DoubleValue(10.0),
                            "MaxSpeed",
                            DoubleValue(18.0),
                            "MinPause",
                            DoubleValue(0.0),
                            "MaxPause",
                            DoubleValue(1.0));
  mobility.Install(nodes);

  ManetAiRoutingHelper manetAi;
  manetAi.Set("Alpha", DoubleValue(1.5));
  manetAi.Set("Beta", DoubleValue(2.5));
  manetAi.Set("Gamma", DoubleValue(4.0));
  manetAi.Set("Delta", DoubleValue(1.0));

  Ipv4ListRoutingHelper list;
  list.Add(manetAi, 10);

  InternetStackHelper internet;
  internet.SetRoutingHelper(list);
  internet.Install(nodes);

  Ipv4AddressHelper ipv4;
  ipv4.SetBase("10.1.0.0", "255.255.0.0");
  Ipv4InterfaceContainer interfaces = ipv4.Assign(devices);

  V4PingHelper ping(interfaces.GetAddress(nNodes - 1));
  ping.SetAttribute("Verbose", BooleanValue(true));
  ping.SetAttribute("Size", UintegerValue(56));
  ApplicationContainer pingApps = ping.Install(nodes.Get(0));
  pingApps.Start(Seconds(5.0));
  pingApps.Stop(Seconds(simTime - 1.0));

  Simulator::Stop(Seconds(simTime));
  Simulator::Run();
  Simulator::Destroy();
  return 0;
}
