#include "ns3/applications-module.h"
#include "ns3/core-module.h"
#include "ns3/flow-monitor-helper.h"
#include "ns3/internet-module.h"
#include "ns3/mobility-module.h"
#include "ns3/network-module.h"
#include "ns3/point-to-point-module.h"

#include <fstream>
#include <iostream>

using namespace ns3;

NS_LOG_COMPONENT_DEFINE("CongestionControlComparison");

class TutorialApp : public Application
{
  public:
    TutorialApp();
    ~TutorialApp() override;

    /**
     * Register this type.
     * \return The TypeId.
     */
    static TypeId GetTypeId();

    /**
     * Setup the socket.
     * \param socket The socket.
     * \param address The destination address.
     * \param packetSize The packet size to transmit.
     * \param nPackets The number of packets to transmit.
     * \param dataRate the data rate to use.
     */
    void Setup(Ptr<Socket> socket,
               Address address,
               uint32_t packetSize,
               uint32_t nPackets,
               DataRate dataRate);

  private:
    void StartApplication() override;
    void StopApplication() override;

    /// Schedule a new transmission.
    void ScheduleTx();
    /// Send a packet.
    void SendPacket();

    Ptr<Socket> m_socket;   //!< The transmission socket.
    Address m_peer;         //!< The destination address.
    uint32_t m_packetSize;  //!< The packet size.
    uint32_t m_nPackets;    //!< The number of packets to send.
    DataRate m_dataRate;    //!< The data rate to use.
    EventId m_sendEvent;    //!< Send event.
    bool m_running;         //!< True if the application is running.
    uint32_t m_packetsSent; //!< The number of packets sent.
};

TutorialApp::TutorialApp()
    : m_socket(nullptr),
      m_peer(),
      m_packetSize(0),
      m_nPackets(0),
      m_dataRate(0),
      m_sendEvent(),
      m_running(false),
      m_packetsSent(0)
{
}

TutorialApp::~TutorialApp()
{
    m_socket = nullptr;
}

/* static */
TypeId
TutorialApp::GetTypeId()
{
    static TypeId tid = TypeId("TutorialApp")
                            .SetParent<Application>()
                            .SetGroupName("Tutorial")
                            .AddConstructor<TutorialApp>();
    return tid;
}

void
TutorialApp::Setup(Ptr<Socket> socket,
                   Address address,
                   uint32_t packetSize,
                   uint32_t nPackets,
                   DataRate dataRate)
{
    m_socket = socket;
    m_peer = address;
    m_packetSize = packetSize;
    m_nPackets = nPackets;
    m_dataRate = dataRate;
}

void
TutorialApp::StartApplication()
{
    m_running = true;
    m_packetsSent = 0;
    m_socket->Bind();
    m_socket->Connect(m_peer);
    SendPacket();
}

void
TutorialApp::StopApplication()
{
    m_running = false;

    if (m_sendEvent.IsRunning())
    {
        Simulator::Cancel(m_sendEvent);
    }

    if (m_socket)
    {
        m_socket->Close();
    }
}

void
TutorialApp::SendPacket()
{
    Ptr<Packet> packet = Create<Packet>(m_packetSize);
    m_socket->Send(packet);

    if (++m_packetsSent < m_nPackets)
    {
        ScheduleTx();
    }
}

void
TutorialApp::ScheduleTx()
{
    if (m_running)
    {
        Time tNext(Seconds(m_packetSize * 8 / static_cast<double>(m_dataRate.GetBitRate())));
        m_sendEvent = Simulator::Schedule(tNext, &TutorialApp::SendPacket, this);
    }
}

static void
congestionChange(Ptr<OutputStreamWrapper> stream, uint32_t oldVal, uint32_t newVal)
{
    *stream->GetStream() << Simulator::Now().GetSeconds() << "\t" << newVal << std::endl;
}

int
main(int argc, char* argv[])
{
    bool verbose = false;
    bool dataRate = true;
    uint32_t bottleneckDataRate = 50;
    int32_t logPacketLossRate = -6;
    uint32_t packetSize = 1024;
    uint32_t port = 5050;
    std::string tcp1 = "ns3::TcpNewReno";      // TcpNewReno
    std::string tcp2 = "ns3::TcpWestwoodPlus"; // TcpAdaptiveReno TcpWestwoodPlus, TcpHighSpeed
    std::string throughputfilename = "out.dat";
    CommandLine cmd(__FILE__);
    cmd.AddValue("verbose", "Tell echo applications to log if true", verbose);
    cmd.AddValue("dataRate", "choose the parameter being varied", dataRate);
    cmd.AddValue("bottleneckDataRate", "Data rate of bottleneck", bottleneckDataRate);
    cmd.AddValue("logPacketLossRate", "Log of packet loss rate", logPacketLossRate);
    cmd.AddValue("tcp2", "Choose the Congestion Control for the second flow", tcp2);
    cmd.AddValue("outfile", "Output file name", throughputfilename);
    cmd.Parse(argc, argv);

    Config::SetDefault("ns3::TcpSocket::SegmentSize", UintegerValue(packetSize));

    NS_LOG_UNCOND("Congestion Control 1:  " << tcp1 << " ;  Congestion Control 2:  " << tcp2
                                            << "\n  bottleneck data rate:  " << bottleneckDataRate
                                            << "\n  log(packet loss rate):  " << logPacketLossRate);

    // defining nodes
    NodeContainer bottleNeckNodes, senderNodes, receiverNodes, tcp1Nodes, tcp2Nodes;
    bottleNeckNodes.Create(2);
    senderNodes.Create(2);
    receiverNodes.Create(2);
    senderNodes.Add(bottleNeckNodes.Get(0));
    receiverNodes.Add(bottleNeckNodes.Get(1));
    tcp1Nodes.Add(senderNodes.Get(0));
    tcp1Nodes.Add(receiverNodes.Get(0));
    tcp2Nodes.Add(senderNodes.Get(1));
    tcp2Nodes.Add(receiverNodes.Get(1));

    // setting up p2p connection
    PointToPointHelper leafHelper, bottleneckHelper;
    NetDeviceContainer tcp1senderDevices, tcp1receiverDevices, tcp2senderDevices,
        tcp2receiverDevices, senderDevices, receiverDevices, bottleneckDevices;

    leafHelper.SetDeviceAttribute("DataRate", StringValue("1Gbps"));
    leafHelper.SetChannelAttribute("Delay", StringValue("1ms"));
    // leafHelper.SetQueue(
    //     "ns3::DropTailQueue",
    //     "MaxSize",
    //     StringValue(std::to_string(bottleneckDataRate * exp10(logPacketLossRate) / packetSize) +
    //                 "p"));

    tcp1senderDevices = leafHelper.Install(senderNodes.Get(0), bottleNeckNodes.Get(0));
    tcp2senderDevices = leafHelper.Install(senderNodes.Get(1), bottleNeckNodes.Get(0));
    senderDevices.Add(tcp1senderDevices);
    senderDevices.Add(tcp2senderDevices);

    tcp1receiverDevices = leafHelper.Install(receiverNodes.Get(0), bottleNeckNodes.Get(1));
    tcp2receiverDevices = leafHelper.Install(receiverNodes.Get(1), bottleNeckNodes.Get(1));
    receiverDevices.Add(tcp1receiverDevices);
    receiverDevices.Add(tcp2receiverDevices);

    bottleneckHelper.SetDeviceAttribute("DataRate",
                                        StringValue(std::to_string(bottleneckDataRate) + "Mbps"));
    bottleneckHelper.SetChannelAttribute("Delay", StringValue("100ms"));
    bottleneckDevices = bottleneckHelper.Install(bottleNeckNodes);

    // error model on bottleneck devices
    Ptr<RateErrorModel> model = CreateObject<RateErrorModel>();
    model->SetAttribute("ErrorRate", DoubleValue(exp10(logPacketLossRate)));
    bottleneckDevices.Get(0)->SetAttribute("ReceiveErrorModel", PointerValue(model));
    bottleneckDevices.Get(1)->SetAttribute("ReceiveErrorModel", PointerValue(model));

    // installing stack
    Config::SetDefault("ns3::TcpL4Protocol::SocketType", StringValue(tcp1));
    InternetStackHelper renoStack;
    renoStack.Install(bottleNeckNodes);
    renoStack.Install(tcp1Nodes);
    Config::SetDefault("ns3::TcpL4Protocol::SocketType", StringValue(tcp2));
    InternetStackHelper tcp2Stack;
    tcp2Stack.Install(tcp2Nodes);

    // assign IP addresses
    Ipv4AddressHelper address;

    Ipv4InterfaceContainer bottleneckInterfaces;
    address.SetBase("10.1.1.0", "255.255.255.0");
    bottleneckInterfaces = address.Assign(bottleneckDevices);

    Ipv4InterfaceContainer senderInterfaces;
    address.SetBase("10.1.2.0", "255.255.255.0");
    senderInterfaces = address.Assign(senderDevices);

    Ipv4InterfaceContainer receiverInterfaces;
    address.SetBase("10.1.3.0", "255.255.255.0");
    receiverInterfaces = address.Assign(receiverDevices);

    Ipv4GlobalRoutingHelper::PopulateRoutingTables();

    Address sinkLocalAddress(InetSocketAddress(Ipv4Address::GetAny(), port));
    PacketSinkHelper packetSinkHelper("ns3::TcpSocketFactory", sinkLocalAddress);

    ApplicationContainer sinkApps;
    for (uint32_t i = 0; i < receiverNodes.GetN(); i++)
    {
        // create sink app on receiver nodes
        sinkApps.Add(packetSinkHelper.Install(receiverNodes.Get(i)));
    }

    for (uint32_t i = 0; i < senderNodes.GetN(); i++)
    {
        // create tutorial apps on sender nodes
        Address receiverAddress(InetSocketAddress(receiverInterfaces.GetAddress(i), port));
        Ptr<Socket> ns3TcpSocket =
            Socket::CreateSocket(senderNodes.Get(i), TcpSocketFactory::GetTypeId());
        Ptr<TutorialApp> app = CreateObject<TutorialApp>();
        app->Setup(ns3TcpSocket, receiverAddress, packetSize, 1000000, DataRate("1Gbps"));
        senderNodes.Get(1)->AddApplication(app);
        app->SetStartTime(Seconds(1.0));
        app->SetStopTime(Seconds(29.0));

        std::ostringstream outstreamfile;
        outstreamfile << "data/congestion_" << i + 1 << "_" << bottleneckDataRate << "_"
                      << logPacketLossRate << ".dat";
        AsciiTraceHelper asciiTraceHelper;
        Ptr<OutputStreamWrapper> stream = asciiTraceHelper.CreateFileStream(outstreamfile.str());
        ns3TcpSocket->TraceConnectWithoutContext("CongestionWindow",
                                                 MakeBoundCallback(&congestionChange, stream));
    }

    // adding events
    sinkApps.Start(Seconds(0.0));
    sinkApps.Stop(Seconds(30.0));

    Simulator::Stop(Seconds(30.0));

    Simulator::Run();

    // calculating flow statistics

    std::ofstream out(throughputfilename, std::ios_base::app);

    FlowMonitorHelper FlowHelper;
    Ptr<FlowMonitor> tcp1Monitor = FlowHelper.Install(tcp1Nodes);
    Ptr<FlowMonitor> tcp2Monitor = FlowHelper.Install(tcp2Nodes);

    FlowMonitor::FlowStatsContainer tcp1Stats = tcp1Monitor->GetFlowStats();
    FlowMonitor::FlowStatsContainer tcp2Stats = tcp2Monitor->GetFlowStats();

    Time now = Simulator::Now(); /* Return the simulator's virtual time. */

    double tcp1TP = 0;
    double tcp2TP = 0;

    for (auto itr : tcp1Stats)
    {
        tcp1TP += (8 * itr.second.rxBytes) / 1e6;
    }
    for (auto itr : tcp2Stats)
    {
        tcp2TP += (8 * itr.second.rxBytes) / 1e6;
    }
    if (dataRate)
        out << bottleneckDataRate << "\t " << (tcp1TP / (1.0 * now.GetSeconds())) << "\t"
            << (tcp2TP / (1.0 * now.GetSeconds()));
    else
        out << exp10(logPacketLossRate) << "\t " << (tcp1TP / (1.0 * now.GetSeconds())) << "\t"
            << (tcp2TP / (1.0 * now.GetSeconds()));
    Simulator::Destroy();

    return 0;
}