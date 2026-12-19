/**
 * @file ldn_icommunication.hpp
 * @brief LDN Communication Service implementation header
 *
 * This service handles all the LDN IPC commands and communicates with
 * the RyuLdn server via our TCP client.
 *
 * @copyright Copyright (c) 2026 ryu_ldn_nx contributors
 * @license GPL-2.0-or-later
 */

#ifndef SYSMODULE_SOURCE_LDN_LDN_ICOMMUNICATION_HPP_
#define SYSMODULE_SOURCE_LDN_LDN_ICOMMUNICATION_HPP_

#include <stratosphere.hpp>
#include <atomic>
#include <memory>
#include "ldn_types.hpp"
#include "ldn_state_machine.hpp"
#include "ldn_node_mapper.hpp"
#include "ldn_proxy_buffer.hpp"
#include "ldn_network_timeout.hpp"
#include "interfaces/icommunication.hpp"
#include "../util/thread_safety.hpp"
#include "../network/client.hpp"

// Forward declarations — P2P types are only held as raw pointers in this
// header (m_p2p_client / m_p2p_server), so their full definitions are not
// required here. The complete headers (p2p_proxy_client.hpp /
// p2p_proxy_server.hpp) are included explicitly in ldn_icommunication.cpp,
// where the types are instantiated (new P2pProxyClient / new P2pProxyServer)
// and their public methods are invoked.
namespace ams::mitm::p2p {
class P2pProxyClient;
class P2pProxyServer;
}  // namespace ams::mitm::p2p

namespace ams::mitm::ldn {

/**
 * @brief LDN Communication Service implementation
 *
 * This class implements the IUserLocalCommunicationService interface,
 * handling all LDN operations and forwarding them to our RyuLdn server
 * via the network client.
 *
 * ## State Management
 *
 * The service maintains an LDN state machine:
 * - None → Initialize → Initialized
 * - Initialized → OpenAccessPoint → AccessPoint
 * - AccessPoint → CreateNetwork → AccessPointCreated
 * - Initialized → OpenStation → Station
 * - Station → Connect → StationConnected
 *
 * State changes are notified via the state change event.
 */
class ICommunicationService {
public:
    /**
     * @brief Constructor
     *
     * @param program_id Program ID of the client process (used to replace
     * LocalCommunicationId=-1)
     */
    /// @gdb{tag="LDN:LIFECYCLE", msg="Communication service created"}
    explicit ICommunicationService(ncm::ProgramId program_id);

    /**
     * @brief Destructor
     */
    /// @gdb{tag="LDN:LIFECYCLE", msg="Communication service destroyed"}
    ~ICommunicationService();

    // ========================================================================
    // Query Operations
    // ========================================================================

    /**
     * @brief Get current communication state
     *
     * @param state Output state value
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetState"}
    Result GetState(ams::sf::Out<u32> state) const;

    /**
     * @brief Get current network information
     *
     * @param buffer Output network info
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetNetworkInfo"}
    Result GetNetworkInfo(ams::sf::Out<NetworkInfo> buffer);

    /**
     * @brief Get assigned IPv4 address
     *
     * @param address Output IP address (host byte order)
     * @param mask Output subnet mask (host byte order)
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetIpv4Address"}
    Result GetIpv4Address(
        ams::sf::Out<u32> address, ams::sf::Out<u32> mask) const;

    /**
     * @brief Get last disconnect reason
     *
     * @param reason Output disconnect reason
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetDisconnectReason"}
    Result GetDisconnectReason(ams::sf::Out<u32> reason) const;

    /**
     * @brief Get security parameters
     *
     * @param out Output security parameter
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetSecurityParameter"}
    Result GetSecurityParameter(ams::sf::Out<SecurityParameter> out);

    /**
     * @brief Get network configuration
     *
     * @param out Output network config
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetNetworkConfig"}
    Result GetNetworkConfig(ams::sf::Out<NetworkConfig> out);

    /**
     * @brief Attach to state change event
     *
     * @param handle Output event handle
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="AttachStateChangeEvent"}
    Result AttachStateChangeEvent(ams::sf::Out<ams::sf::CopyHandle> handle);

    /**
     * @brief Get network info with node updates
     *
     * @param buffer Output network info
     * @param pUpdates Output node update array
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="GetNetworkInfoLatestUpdate"}
    Result GetNetworkInfoLatestUpdate(
        ams::sf::Out<NetworkInfo> buffer,
        ams::sf::OutArray<NodeLatestUpdate> pUpdates);

    /**
     * @brief Scan for available networks
     *
     * @param count Output number of networks found
     * @param buffer Output network info array
     * @param channel Channel to scan (0 for all)
     * @param filter Scan filter
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Scan"}
    Result Scan(
        ams::sf::Out<u32> count,
        ams::sf::OutAutoSelectArray<NetworkInfo> buffer,
        u16 channel,
        const ScanFilter& filter);

    // ========================================================================
    // Access Point Operations
    // ========================================================================

    /**
     * @brief Open as access point (host mode)
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="OpenAccessPoint"}
    Result OpenAccessPoint();

    /**
     * @brief Close access point
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="CloseAccessPoint"}
    Result CloseAccessPoint();

    /**
     * @brief Create a network
     *
     * @param data Network creation configuration
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="CreateNetwork"}
    Result CreateNetwork(const CreateNetworkConfig& data);

    /**
     * @brief Destroy the network
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="DestroyNetwork"}
    Result DestroyNetwork();

    /**
     * @brief Set advertise data
     *
     * @param data Advertise data buffer
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="SetAdvertiseData"}
    Result SetAdvertiseData(ams::sf::InAutoSelectBuffer data);

    /**
     * @brief Set station accept policy
     *
     * @param policy Accept policy
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="SetStationAcceptPolicy"}
    Result SetStationAcceptPolicy(u8 policy);

    // ========================================================================
    // Station Operations
    // ========================================================================

    /**
     * @brief Open as station (client mode)
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="OpenStation"}
    Result OpenStation();

    /**
     * @brief Close station
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="CloseStation"}
    Result CloseStation();

    /**
     * @brief Connect to a network
     *
     * @param dat Connection parameters (security config, user config, version,
     * option)
     * @param data Network to connect to
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Connect"}
    Result Connect(const ConnectNetworkData& dat, const NetworkInfo& data);

    /**
     * @brief Disconnect from network
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Disconnect"}
    Result Disconnect();

    // ========================================================================
    // Lifecycle Operations
    // ========================================================================

    /**
     * @brief Initialize the service
     *
     * @param client_process_id Client process ID
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Initialize"}
    Result Initialize(const ams::sf::ClientProcessId& client_process_id);

    /**
     * @brief Finalize the service
     *
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Finalize"}
    Result Finalize();

    /**
     * @brief Initialize with system flags
     *
     * @param unk Unknown parameter
     * @param client_process_id Client process ID
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="InitializeSystem2"}
    Result InitializeSystem2(
        u64 unk, const ams::sf::ClientProcessId& client_process_id);

    // ========================================================================
    // Private Network Operations
    // ========================================================================

    /**
     * @brief Scan for private networks
     *
     * Same as Scan() but includes private networks in results.
     *
     * @param count Output number of networks found
     * @param buffer Output network info array
     * @param channel Channel to scan (0 for all)
     * @param filter Scan filter
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="ScanPrivate"}
    Result ScanPrivate(
        ams::sf::Out<u32> count,
        ams::sf::OutAutoSelectArray<NetworkInfo> buffer,
        u16 channel,
        const ScanFilter& filter);

    /**
     * @brief Create a private (password-protected) network
     *
     * @param data Network configuration including security parameter
     * @param addressList Address list buffer
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="CreateNetworkPrivate"}
    Result CreateNetworkPrivate(
        const CreateNetworkPrivateConfig& data,
        ams::sf::InPointerBuffer addressList);

    /**
     * @brief Connect to a private network
     *
     * @param data Connection data including security parameter
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="ConnectPrivate"}
    Result ConnectPrivate(const ConnectPrivateData& data);

    // ========================================================================
    // Other Operations
    // ========================================================================

    /**
     * @brief Set wireless controller restriction
     * @return Result code (stub)
     */
    /// @gdb{tag="LDN:OPS", msg="SetWirelessControllerRestriction"}
    static Result SetWirelessControllerRestriction();

    /**
     * @brief Reject a node from the network
     *
     * @param nodeId Node ID to reject
     * @return Result code
     */
    /// @gdb{tag="LDN:OPS", msg="Reject: nodeId=%u", args="$x1"}
    Result Reject(u32 nodeId);

    /**
     * @brief Add entry to accept filter
     * @return Result code (stub)
     */
    /// @gdb{tag="LDN:OPS", msg="AddAcceptFilterEntry"}
    static Result AddAcceptFilterEntry();

    /**
     * @brief Clear accept filter
     * @return Result code (stub)
     */
    /// @gdb{tag="LDN:OPS", msg="ClearAcceptFilter"}
    static Result ClearAcceptFilter();

private:
    /**
     * @brief Connect to RyuLdn server
     * @return Result code
     */
    /// @gdb{tag="LDN:ASYNC", msg="ConnectToServer: entering"}
    Result ConnectToServer();

    /**
     * @brief Disconnect from RyuLdn server
     */
    /// @gdb{tag="LDN:ASYNC", msg="DisconnectFromServer: entering"}
    void DisconnectFromServer();

    /**
     * @brief Check if connected to server
     * @return true if connected and ready
     */
    /// @gdb{tag="LDN:ASYNC", msg="IsServerConnected: queried"}
    bool IsServerConnected() const;

private:
    /**
     * @brief Handle packet received from server
     * @param id Packet type
     * @param data Packet payload
     * @param size Payload size
     */
    /// @gdb{tag="LDN:ASYNC", msg="HandleServerPacket: id=%u size=%zu",
    /// args="$x2, $x3"}
    void HandleServerPacket(
        ryu_ldn::protocol::PacketId id, const uint8_t* data, size_t size);
    /**
     * @brief Handle Connected packet from server
     *
     * Server confirms we joined/created a network. Contains NetworkInfo
     * with node data, which we fix up (sceneId, localCommId, channel)
     * and then signal state change.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleConnectedPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle SyncNetwork packet from server
     *
     * Server sends updated network state. We update NetworkInfo,
     * fix sceneId/localCommId, and signal state change.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleSyncNetworkPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle ProxyConfig packet from server
     *
     * Stores the proxy configuration and the virtual IP and subnet mask, and
     * sets the local IP of the proxy socket manager.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleProxyConfigPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle ExternalProxy packet from server
     *
     * Server sends P2P proxy info. We skip self-loopback, ignore
     * if P2P disabled, or spawn a connect thread for remote peers.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleExternalProxyPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle ProxyData packet from server
     *
     * Server relays game data from other players. Routes to BSD MITM
     * proxy sockets or falls back to legacy buffer.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleProxyDataPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle NetworkError packet from server
     *
     * Server reports a network error. Disables P2P on PortUnreachable
     * and signals the error event.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleNetworkErrorPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Handle ScanReply packet from server
     *
     * Server sends one network info for each discovered network.
     * Results are stored in the scan buffer and sceneId/localCommId
     * are fixed for Ryujinx compatibility.
     *
     * @param data Packet payload
     * @param size Payload size
     */
    void HandleScanReplyPacket(const uint8_t* data, size_t size)
        RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Wait for a specific packet response from server
     * @param expected_id Expected packet type
     * @param timeout_ms Timeout in milliseconds
     * @return true if packet received, false on timeout
     */
    /// @gdb{tag="LDN:ASYNC", msg="WaitForResponse: expected_id=%u
    /// timeout_ms=%lu", args="$x1, $x2"}
    bool WaitForResponse(
        ryu_ldn::protocol::PacketId expected_id, uint64_t timeout_ms);

private:
    LdnStateMachine m_state_machine;  ///< Thread-safe state machine

    // Scalar state, grouped by size to avoid alignment padding (declared
    // before the large members; none of these appears in the constructor
    // initializer list, so the order is free).
    u64 m_error_state{0};             ///< Error state flag
    u64 m_client_process_id{0};       ///< Client game process ID
    u64 m_local_communication_id{0};  ///< LocalCommunicationId from NACP
    size_t m_scan_result_count RYU_GUARDED_BY(m_shared_mutex){
        0};                           ///< Number of scan results
    size_t m_advertise_data_size{0};  ///< Size of advertise data
    u32 m_ipv4_address RYU_GUARDED_BY(m_shared_mutex){
        0};  ///< Assigned IPv4 address
    u32 m_subnet_mask RYU_GUARDED_BY(m_shared_mutex){0};  ///< Subnet mask
    DisconnectReason m_disconnect_reason{
        DisconnectReason::None};  ///< Last disconnect reason
    ryu_ldn::protocol::PacketId m_last_response_id{
        ryu_ldn::protocol::PacketId::Initialize};  ///< Last received packet ID
    ryu_ldn::protocol::NetworkErrorCode m_last_network_error{
        ryu_ldn::protocol::NetworkErrorCode::None};  ///< Last error from server
    u16 m_expected_scene_id{0};  ///< Expected sceneId from Scan filter
    bool m_network_connected RYU_GUARDED_BY(m_shared_mutex){
        false};  ///< True when in active network session
    bool m_p2p_connect_thread_initialized{false};  ///< P2P thread created
    bool m_recv_thread_stopped{false};  ///< True if Finalize() stopped recv

    NetworkInfo m_network_info
        RYU_GUARDED_BY(m_shared_mutex);  ///< Current network info

    ryu_ldn::network::RyuLdnClient
        m_server_client;                   ///< Server communication client
    std::atomic<bool> m_server_connected;  ///< Server connection status

    LdnNodeMapper m_node_mapper;    ///< Node ID to IP mapping
    LdnProxyBuffer m_proxy_buffer;  ///< Incoming proxy data buffer

    // Response handling with events (like Ryujinx
    // ManualResetEvent/AutoResetEvent) Using AutoClear for response/scan/reject
    // so TimedWaitAny consumes the signal automatically — mirrors C#
    // WaitHandle.WaitAny semantics exactly.
    //
    // Each os::Event serves a distinct, non-overlapping purpose:
    //   m_response_event  — Connect/CreateNetwork/ConnectPrivate handshake
    //                       reply (Connected / RejectReply /
    //                       ProxyConnectReply). Single-use per IPC call;
    //                       re-armed on each request.
    //   m_scan_event      — Scan / ScanPrivate batch end (ScanReplyEnd).
    //                       Routed through TimedWaitAny separately from the
    //                       single-packet response event because a scan
    //                       produces N ScanReply packets followed by one
    //                       ScanReplyEnd, so the wake-up condition differs.
    //   m_error_event     — Asynchronous NetworkError from the server (e.g.
    //                       PortUnreachable disabling P2P). Independent from
    //                       the response event so an unsolicited error cannot
    //                       be mistaken for a reply to a synchronous call.
    //   m_reject_event    — RejectReply (host kicked us). Distinct from
    //                       m_response_event because Reject can arrive
    //                       out-of-band while a different IPC call is in
    //                       progress, and WaitForResponse must not consume it.
    //   m_handshake_event — RyuLdnClient reached Ready (TCP + Initialize
    //                       handshake complete). Decouples the IPC connect
    //                       path from the network client's state callback.
    //
    // These events cannot be merged: each one is signalled from a different
    // receive-thread code path and waited on by a different IPC handler.
    // Merging them would force every waiter to re-dispatch on packet id,
    // reintroducing the spurious-wake-up bug fixed by the per-event split.
    os::Event m_response_event;  ///< Signaled when expected response received
    os::Event m_scan_event;    ///< Signaled when scan completes (ScanReplyEnd)
    os::Event m_error_event;   ///< Signaled on network error
    os::Event m_reject_event;  ///< Signaled when reject reply received
    os::Event
        m_handshake_event;  ///< Signaled when RyuLdnClient reaches Ready state

    // Scan results buffer (reduced to save ~18KB of memory)
    static constexpr size_t MAX_SCAN_RESULTS =
        8;  ///< Max networks from scan (reduced from 24)
    NetworkInfo m_scan_results[MAX_SCAN_RESULTS] RYU_GUARDED_BY(
        m_shared_mutex){};  ///< Scan results buffer

    // Advertise data buffer
    uint8_t m_advertise_data[384]{};  ///< Stored advertise data

    // Game version (like Ryujinx _gameVersion)
    uint8_t
        m_game_version[16]{};  ///< Game version string for CreateAccessPoint

    // Network connected flag (like Ryujinx _networkConnected)

    // Node state tracking for GetNetworkInfoLatestUpdate
    bool m_prev_node_connected[NodeCountMax] RYU_GUARDED_BY(
        m_shared_mutex){};  ///< Previous connected state
                            ///< of each node

    // Last network error (like Ryujinx _lastError)

    // P2P Proxy support (like Ryujinx _useP2pProxy, _connectedProxy,
    // _hostedProxy, Config)
    bool m_use_p2p_proxy;  ///< True if P2P proxy enabled
    ryu_ldn::protocol::ProxyConfig m_proxy_config
        RYU_GUARDED_BY(m_shared_mutex);  ///< Current proxy configuration
    ryu_ldn::protocol::ExternalProxyConfig
        m_external_proxy_config;  ///< External proxy config
    // Owning pointers (cppcoreguidelines-owning-memory): released
    // automatically on service destruction — no manual delete path
    // can be forgotten.
    std::unique_ptr<p2p::P2pProxyClient>
        m_p2p_client;  ///< Connected P2P proxy client (joiner side)
    // Guards the m_p2p_client pointer and its use by the IPC send path. The
    // async connect worker, the IPC threads (Finalize, CloseAccessPoint,
    // SendTo) and the inactivity timer all reach the client.
    /// Mutex guarding m_p2p_client (see comment above)
    os::SdkMutex m_p2p_client_mutex;
    std::unique_ptr<p2p::P2pProxyServer>
        m_p2p_server;  ///< Hosted P2P proxy server (host side)

    // Async ExternalProxy connect thread — mirrors Ryujinx's architecture
    // where HandleExternalProxy runs on the receive thread (NetCoreServer
    // OnReceived) instead of the request thread, so the server's
    // `Connected` packet can still be parsed while the P2P client is
    // mid-handshake. Now that the receive thread is dedicated and never
    // blocks on P2P connect, this stays for compatibility.
    /// Worker thread running the async ExternalProxy connect
    os::ThreadType m_p2p_connect_thread{};
    /// True while the connect worker is running
    std::atomic<bool> m_p2p_connect_thread_active{false};
    /// True once m_p2p_connect_thread was created (so it can be joined)
    /// ExternalProxy config handed to the connect worker
    ryu_ldn::protocol::ExternalProxyConfig m_pending_p2p_config{};

    // Inactivity timeout (like Ryujinx _timeout)
    NetworkTimeout m_inactivity_timeout;  ///< Auto-disconnect after idle period

    // Dedicated receive thread — reads packets from master TCP and dispatches
    // them via HandleServerPacket immediately, like NetCoreServer's OnReceived
    // callback in Ryujinx. IPC handlers no longer call update(); they wait on
    // os::Event (via TimedWaitAny) which the receive thread signals.
    os::ThreadType m_recv_thread{};  ///< Receive thread (replaces bg thread)
    std::atomic<bool> m_recv_thread_running;  ///< Receive thread running flag

    // Mutex protecting shared state written by the receive thread and read
    // by IPC handlers: m_network_info, m_network_connected, m_scan_results,
    // m_scan_result_count, m_ipv4_address, m_subnet_mask, m_disconnect_reason,
    // m_prev_node_connected, m_last_network_error, m_last_response_id,
    // m_proxy_config.
    // Lock order: g_active_service_mutex > RyuLdnClient::m_op_mutex >
    // m_shared_mutex > leaf locks. Never call m_server_client.connect(),
    // disconnect() or update() while holding m_shared_mutex.
    // m_p2p_client_mutex sits outside this chain.
    // Send operations on m_server_client are already serialized by TcpClient's
    // internal m_send_mutex.
    mutable os::SdkMutex m_shared_mutex;  ///< Protects shared state

    /**
     * @brief Receive thread entry point
     * @param arg Pointer to ICommunicationService instance
     */
    /// @gdb{tag="LDN:ASYNC", msg="ReceiveThreadEntry: thread started arg=%p",
    /// args="$x0"}
    static void ReceiveThreadEntry(void* arg);

    /**
     * @brief Receive thread main loop — reads packets, dispatches immediately
     */
    /// @gdb{tag="LDN:ASYNC", msg="ReceiveThreadFunc: loop iteration"}
    void ReceiveThreadFunc();

    /**
     * @brief Async P2P connect thread entry — see m_p2p_connect_thread
     * @param arg Pointer to ICommunicationService instance
     */
    /// @gdb{tag="LDN:ASYNC", msg="P2pConnectThreadEntry: thread started
    /// arg=%p", args="$x0"}
    static void P2pConnectThreadEntry(void* arg);

    /**
     * @brief Packet callback registered on the server client (C function
     * pointer)
     * @param id Packet type
     * @param data Packet payload
     * @param size Payload size in bytes
     * @param user_data Pointer to the ICommunicationService instance
     */
    static void OnServerPacket(
        ryu_ldn::protocol::PacketId id,
        const uint8_t* data,
        size_t size,
        void* user_data);

    /**
     * @brief State callback registered on the server client (C function
     * pointer)
     * @param old_state Previous connection state (unused)
     * @param new_state New connection state; Ready signals the handshake event
     * @param user_data Pointer to the ICommunicationService instance
     */
    static void OnServerStateChange(
        ryu_ldn::network::ConnectionState old_state,
        ryu_ldn::network::ConnectionState new_state,
        void* user_data);

    // Program ID for LocalCommunicationId replacement (like Ryujinx NeedsRealId
    // handling)
    ncm::ProgramId m_program_id;  ///< Client program ID (title ID)

    /**
     * @brief Static callback for inactivity timeout
     *
     * Called when the timeout expires. Disconnects from server.
     */
    static void OnInactivityTimeout();

    /**
     * @brief Find our local node ID in the network info
     *
     * Searches through the nodes array to find the node matching our
     * m_ipv4_address. Returns 0xFF if not found.
     *
     * @return Node ID (0-7) or 0xFF if not found
     */
    u8 FindLocalNodeId() const RYU_REQUIRES(m_shared_mutex);

    /**
     * @brief Consume last network error (like Ryujinx ConsumeNetworkError)
     *
     * Returns the last error and resets it to None.
     *
     * @return Last network error code
     */
    ryu_ldn::protocol::NetworkErrorCode ConsumeNetworkError();

    /**
     * @brief Handle ExternalProxy packet - connect to P2P host
     *
     * Called when server sends ExternalProxyConfig indicating a P2P host
     * is available. Creates P2pProxyClient and establishes direct connection.
     *
     * @param config ExternalProxyConfig from master server
     */
    void HandleExternalProxyConnect(
        const ryu_ldn::protocol::ExternalProxyConfig& config);

    /**
     * @brief Disconnect from P2P proxy if connected
     *
     * Called from any thread but the async connect worker. While the worker
     * is in flight it is the only owner allowed to free the client (it holds
     * a raw pointer to it): the client is then only disconnected, which
     * makes the worker's blocking steps fail, and the worker frees it.
     * Otherwise the client is detached under m_p2p_client_mutex and
     * destroyed outside the lock.
     */
    void DisconnectP2pProxy();

    /**
     * @brief Disconnect and free the P2P client (async connect worker only)
     *
     * Same detach as DisconnectP2pProxy but unconditional: the worker is the
     * sole user of the raw pointer, so it may free it.
     */
    void ResetP2pClient();

    /**
     * @brief Start P2P proxy server for hosting
     *
     * Called when creating a network. Starts P2pProxyServer and attempts
     * UPnP NAT punch to allow direct P2P connections.
     *
     * @return true if server started (UPnP may or may not succeed)
     */
    bool StartP2pProxyServer();

    /**
     * @brief Stop P2P proxy server if running
     */
    void StopP2pProxyServer();

    /**
     * @brief Handle ExternalProxyToken from master server
     *
     * Called when master server notifies us a joiner is about to connect.
     * Adds token to waiting list for authentication.
     *
     * @param token Token for the expected joiner
     */
    void HandleExternalProxyToken(
        const ryu_ldn::protocol::ExternalProxyToken& token);

public:
    /**
     * @brief Send ProxyData to server (for BSD MITM callback)
     *
     * This method is called by the BSD MITM layer to send game socket data
     * through the LDN server connection.
     *
     * @param header ProxyData header with addressing info
     * @param data Packet payload
     * @param data_len Payload length
     * @return ClientOpResult indicating success or failure
     */
    /// @gdb{tag="LDN:OPS", msg="SendProxyDataToServer"}
    ryu_ldn::network::ClientOpResult SendProxyDataToServer(
        const ryu_ldn::protocol::ProxyDataHeader& header,
        const void* data,
        size_t data_len);
};

// Verify interface compliance
static_assert(ams::mitm::ldn::IsICommunicationInterface<ICommunicationService>);

}  // namespace ams::mitm::ldn
#endif  // SYSMODULE_SOURCE_LDN_LDN_ICOMMUNICATION_HPP_
