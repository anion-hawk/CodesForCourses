#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/ssid.h"
#include "ns3/stats-module.h"
#include "ns3/yans-wifi-helper.h"

#include <fstream>
#include <iostream>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("WirelessDumbbellTopologyStatic");

Ptr<FlowMonitor> flowMonitor, senderMonitor, receiverMonitor;

void
CalculateAverageMetrics()
{
    FlowMonitor::FlowStatsContainer totalStats = flowMonitor->GetFlowStats();
    FlowMonitor::FlowStatsContainer senderStats = senderMonitor->GetFlowStats();
    FlowMonitor::FlowStatsContainer receiverStats = receiverMonitor->GetFlowStats();

    Time now = Simulator::Now(); /* Return the simulator's virtual time. */

    double totalMBitsRx = 0;
    double totalPacketsTX = 0;
    double totalPacketsRX = 0;

    for (auto itr : totalStats)
    {
        totalMBitsRx += (8 * itr.second.rxBytes) / 1e6;
    }
    for (auto itr : senderStats)
    {
        totalPacketsTX += itr.second.txPackets;
    }
    for (auto itr : receiverStats)
    {
        totalPacketsRX += itr.second.rxPackets;
    }

    std::cout << (totalMBitsRx / (1.0 * now.GetSeconds())) << "\t"
              << totalPacketsRX / totalPacketsTX;
}

int
main(int argc, char* argv[])
{
    // initialize

    bool verbose = false;
    uint32_t nNodes = 20;
    uint32_t nFlows = 20;
    uint32_t packetRate = 200;
    uint32_t coverageArea = 3;
    uint32_t packetSize = 1024;
    uint32_t port = 5005;
    uint32_t txRange = 5;

    CommandLine cmd(__FILE__);

    cmd.AddValue("verbose", "Tell echo applications to log if true", verbose);
    cmd.AddValue("nNodes", "Number of nodes on each side of bottleneck", nNodes);
    cmd.AddValue("nFlows", "Number of flows created in the network", nFlows);
    cmd.AddValue("packetRate", "Number of packets per second", packetRate);
    cmd.AddValue("coverageArea", "Coverage area of Transmission Range", coverageArea);

    cmd.Parse(argc, argv);

    nFlows = std::max(nFlows, nNodes / 2);

    if (verbose)
    {
        LogComponentEnable("OnOffApplication", LOG_LEVEL_INFO);
        LogComponentEnable("PacketSink", LOG_LEVEL_INFO);
    }

    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(packetSize));

    // defining nodes

    NodeContainer p2pNodes, senderNodes, receiverNodes, senderAPNode, receiverAPNode;
    p2pNodes.Create(2);
    senderAPNode.Add(p2pNodes.Get(0));
    senderNodes.Create(nNodes / 2);
    receiverAPNode.Add(p2pNodes.Get(1));
    receiverNodes.Create(nNodes / 2);

    // setting up p2p connection

    PointToPointHelper p2pHelper;
    p2pHelper.SetDeviceAttribute("DataRate", StringValue("1Mbps"));
    p2pHelper.SetChannelAttribute("Delay", StringValue("20ms"));

    NetDeviceContainer p2pDevices;
    p2pDevices = p2pHelper.Install(p2pNodes);

    // setting up wifi connection

    YansWifiChannelHelper senderChannel = YansWifiChannelHelper::Default();
    YansWifiChannelHelper receiverChannel = YansWifiChannelHelper::Default();
    senderChannel.AddPropagationLoss("ns3::RangePropagationLossModel",
                                     "MaxRange",
                                     DoubleValue(coverageArea * txRange));
    receiverChannel.AddPropagationLoss("ns3::RangePropagationLossModel",
                                       "MaxRange",
                                       DoubleValue(coverageArea * txRange));
    YansWifiPhyHelper senderPhy, receiverPhy;
    senderPhy.SetChannel(senderChannel.Create());
    receiverPhy.SetChannel(receiverChannel.Create());

    WifiHelper wifi;
    WifiMacHelper senderMac, receiverMac;
    Ssid senderSsid = Ssid("ns-3-ssid-sender");
    Ssid receiverSsid = Ssid("ns-3-ssid-receiver");

    senderMac.SetType("ns3::StaWifiMac",
                      "Ssid",
                      SsidValue(senderSsid),
                      "ActiveProbing",
                      BooleanValue(false));
    receiverMac.SetType("ns3::StaWifiMac",
                        "Ssid",
                        SsidValue(receiverSsid),
                        "ActiveProbing",
                        BooleanValue(false));

    NetDeviceContainer senderDevices, receiverDevices;
    senderDevices = wifi.Install(senderPhy, senderMac, senderNodes);
    receiverDevices = wifi.Install(receiverPhy, receiverMac, receiverNodes);

    senderMac.SetType("ns3::ApWifiMac", "Ssid", SsidValue(senderSsid));
    receiverMac.SetType("ns3::ApWifiMac", "Ssid", SsidValue(receiverSsid));

    NetDeviceContainer senderAPDevice, receiverAPDevice;
    senderAPDevice = wifi.Install(senderPhy, senderMac, senderAPNode);
    receiverAPDevice = wifi.Install(receiverPhy, receiverMac, receiverAPNode);

    // setting mobility

    MobilityHelper mobilityHelper;
    mobilityHelper.SetPositionAllocator("ns3::GridPositionAllocator",
                                        "MinX",
                                        DoubleValue(0.0),
                                        "MinY",
                                        DoubleValue(0.5),
                                        "DeltaX",
                                        DoubleValue(0.0),
                                        "DeltaY",
                                        DoubleValue(0.5),
                                        "GridWidth",
                                        UintegerValue(600),
                                        "LayoutType",
                                        StringValue("RowFirst"));

    mobilityHelper.SetMobilityModel("ns3::ConstantPositionMobilityModel");
    mobilityHelper.Install(senderNodes);
    mobilityHelper.Install(p2pNodes);
    mobilityHelper.Install(receiverNodes);

    // installing stack

    InternetStackHelper stack;
    stack.Install(p2pNodes);
    stack.Install(senderNodes);
    stack.Install(receiverNodes);

    // assign IP addresses

    Ipv4AddressHelper address;

    Ipv4InterfaceContainer p2pInterfaces;
    address.SetBase("10.1.1.0", "255.255.255.0");
    p2pInterfaces = address.Assign(p2pDevices);

    Ipv4InterfaceContainer senderInterfaces, senderAPInterface;
    address.SetBase("10.1.2.0", "255.255.255.0");
    senderAPInterface = address.Assign(senderAPDevice);
    senderInterfaces = address.Assign(senderDevices);

    Ipv4InterfaceContainer receiverInterfaces, receiverAPInterface;
    address.SetBase("10.1.3.0", "255.255.255.0");
    receiverAPInterface = address.Assign(receiverAPDevice);
    receiverInterfaces = address.Assign(receiverDevices);

    // installing applications

    OnOffHelper onOffHelper("ns3::TcpSocketFactory", Address());
    onOffHelper.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
    onOffHelper.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
    onOffHelper.SetConstantRate(DataRate(packetSize * packetRate), packetSize);

    Address sinkLocalAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
    PacketSinkHelper packetSinkHelper("ns3::TcpSocketFactory", sinkLocalAddress);

    ApplicationContainer sinkApps;
    for (uint32_t i = 0; i < receiverNodes.GetN(); i++)
    {
        // create sink app on receiver nodes
        sinkApps.Add(packetSinkHelper.Install(receiverNodes.Get(i)));
    }

    ApplicationContainer onOffApps;
    for (uint i = 0, j = 0; j < nFlows; j++)
    {
        AddressValue receiverAddress(InetSocketAddress(receiverInterfaces.GetAddress(i), port));

        onOffHelper.SetAttribute("Remote", receiverAddress);
        onOffApps.Add(onOffHelper.Install(senderNodes.Get(i)));

        i = (i + 1) % senderNodes.GetN();
    }

    // routing

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    // flow monitor for metrics
    FlowMonitorHelper flowHelper;
    flowMonitor = flowHelper.InstallAll();
    senderMonitor = flowHelper.Install(senderNodes);
    receiverMonitor = flowHelper.Install(receiverNodes);

    // adding events
    sinkApps.Start(Seconds(0.0));
    sinkApps.Stop(Seconds(30.0));

    onOffApps.Start(Seconds(1.0));
    onOffApps.Stop(Seconds(20.0));

    Simulator::Schedule(Seconds(30.0), &CalculateAverageMetrics);

    Simulator::Stop(Seconds(31.0));

    // running simulation

    Simulator::Run();
    Simulator::Destroy();
    return 0;
}
