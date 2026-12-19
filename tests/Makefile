#---------------------------------------------------------------------------------
# ryu_ldn_nx - Unit Tests Makefile
#---------------------------------------------------------------------------------

# Compiler settings (host, not Switch)
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -O0
CXXFLAGS += -I../sysmodule/source
# Host stand-ins for Stratosphere/libnx (tests only, never seen by the sysmodule build)
CXXFLAGS += -Istubs
# Stubs that wrap a system header via #include_next: -isystem keeps the
# GCC-extension diagnostic of -Wpedantic out of them without any suppression.
CXXFLAGS += -isystem stubs/system
CXXFLAGS += -DTEST_BUILD
# Strict diagnostics, every warning is an error: a regression fails the build.
# Fix the code, never add a -Wno-* flag (scripts/style.py rejects them).
STRICT_WARNINGS := -Wpedantic -Wshadow -Wconversion -Wsign-conversion \
    -Wold-style-cast -Wcast-qual -Wnull-dereference -Wdouble-promotion \
    -Wformat=2 -Wuseless-cast -Wduplicated-cond -Wlogical-op \
    -Woverloaded-virtual -Wnon-virtual-dtor -Wimplicit-fallthrough
CXXFLAGS += $(STRICT_WARNINGS) -Werror
# Independent-position executable with full RELRO (read-only GOT, eager
# binding) so the host test binaries carry the same hardening as a distro
# build. The libc interposers of the suites keep working: the full suite passes
# as PIE (see Technique-Changelog).
LDFLAGS += -pie -Wl,-z,relro,-z,now

# Compile-time and library hardening, always on: libstdc++ container and
# string assertions, stack protector, stack clash protection, and the
# control-flow protection of the host toolchain.
CXXFLAGS += -D_GLIBCXX_ASSERTIONS -fstack-protector-strong \
    -fstack-clash-protection -fcf-protection

# Sanitizer build (optional): make SANITIZE=address,undefined test
#                             make SANITIZE=thread test
# Any report aborts the test (no recovery). _FORTIFY_SOURCE is not used:
# it needs -O1 and GCC 12 then reports a false -Wstringop-overflow in the
# dead branch of PacketBuffer::append (see BLOCKED.md).
ifdef SANITIZE
CXXFLAGS += -fsanitize=$(SANITIZE) -fno-sanitize-recover=all \
    -fno-omit-frame-pointer
LDFLAGS += -fsanitize=$(SANITIZE)
# allocator_may_return_null: the tests drive the nothrow allocation-failure
# paths on purpose (a huge size must make `new (std::nothrow)` return null,
# as it does on the Switch heap); ASan would otherwise abort on the request.
# Leaks (LSan) and every UBSan report stay fatal.
export ASAN_OPTIONS := allocator_may_return_null=1:detect_leaks=1:strict_string_checks=1:detect_stack_use_after_return=1
export UBSAN_OPTIONS := print_stacktrace=1:halt_on_error=1
export TSAN_OPTIONS := allocator_may_return_null=1:halt_on_error=1:second_deadlock_stack=1
endif

# Coverage flags (optional)
ifdef COVERAGE
CXXFLAGS += --coverage
LDFLAGS += --coverage
endif

#---------------------------------------------------------------------------------
# Source files
#---------------------------------------------------------------------------------
# Test sources
TEST_SOURCES := \
	protocol_tests.cpp \
	config_tests.cpp \
	config_manager_tests.cpp \
	log_tests.cpp \
	socket_tests.cpp \
	tcp_client_tests.cpp \
	connection_state_tests.cpp \
	reconnect_tests.cpp \
	client_tests.cpp \
	ldn_types_tests.cpp \
	ldn_state_machine_tests.cpp \
	ldn_proxy_tests.cpp \
	ldn_error_handling_tests.cpp \
	ldn_integration_tests.cpp \
	overlay_tests.cpp \
	ipc_config_tests.cpp \
	config_ipc_service_tests.cpp \
	shared_state_tests.cpp \
	ldn_packet_dispatcher_tests.cpp \
	ldn_session_handler_tests.cpp \
	ldn_proxy_handler_tests.cpp \
	ldn_handler_integration_tests.cpp \
	upnp_tests.cpp \
	p2p_proxy_tests.cpp \
	p2p_proxy_client_tests.cpp \
	p2p_integration_tests.cpp \
	p2p_create_network_tests.cpp \
	ephemeral_port_pool_tests.cpp \
	ldn_node_mapper_tests.cpp \
	ldn_network_timeout_tests.cpp \
	ldn_proxy_buffer_tests.cpp \
	ldn_state_machine_real_tests.cpp \
	ldn_shared_state_real_tests.cpp \
	ldn_client_process_monitor_tests.cpp \
	game_whitelist_tests.cpp \
	ldn_config_service_tests.cpp \
	config_ipc_service_real_tests.cpp \
	upnp_port_mapper_tests.cpp \
	dns_wrap_tests.cpp \
	proxy_socket_tests.cpp \
	p2p_proxy_client_real_tests.cpp \
	p2p_proxy_server_real_tests.cpp \
	ldn_mitm_service_tests.cpp \
	ldn_icommunication_real_tests.cpp \
	bsd_mitm_service_tests.cpp \
	main_tests.cpp

# Implementation sources needed for tests
IMPL_SOURCES := \
	../sysmodule/source/config/config.cpp \
	../sysmodule/source/config/config_manager.cpp \
	../sysmodule/source/debug/log.cpp \
	../sysmodule/source/network/socket.cpp \
	../sysmodule/source/network/tcp_client.cpp \
	../sysmodule/source/network/connection_state.cpp \
	../sysmodule/source/network/reconnect.cpp \
	../sysmodule/source/network/client.cpp

TEST_OBJECTS := $(TEST_SOURCES:.cpp=.o)
IMPL_OBJECTS := $(notdir $(IMPL_SOURCES:.cpp=.o))

# Targets
TARGET_PROTOCOL := run_protocol_tests
TARGET_CONFIG := run_config_tests
TARGET_CONFIG_MANAGER := run_config_manager_tests
TARGET_LOG := run_log_tests
TARGET_SOCKET := run_socket_tests
TARGET_TCP_CLIENT := run_tcp_client_tests
TARGET_CONNECTION_STATE := run_connection_state_tests
TARGET_RECONNECT := run_reconnect_tests
TARGET_CLIENT := run_client_tests
TARGET_LDN_TYPES := run_ldn_types_tests
TARGET_LDN_STATE_MACHINE := run_ldn_state_machine_tests
TARGET_LDN_PROXY := run_ldn_proxy_tests
TARGET_LDN_ERROR := run_ldn_error_handling_tests
TARGET_LDN_INTEGRATION := run_ldn_integration_tests
TARGET_OVERLAY := run_overlay_tests
TARGET_IPC_CONFIG := run_ipc_config_tests
TARGET_CONFIG_IPC_SERVICE := run_config_ipc_service_tests
TARGET_SHARED_STATE := run_shared_state_tests
TARGET_PACKET_DISPATCHER := run_packet_dispatcher_tests
TARGET_SESSION_HANDLER := run_session_handler_tests
TARGET_PROXY_HANDLER := run_proxy_handler_tests
TARGET_HANDLER_INTEGRATION := run_handler_integration_tests
TARGET_UPNP := run_upnp_tests
TARGET_P2P_PROXY := run_p2p_proxy_tests
TARGET_P2P_CLIENT := run_p2p_proxy_client_tests
TARGET_P2P_INTEGRATION := run_p2p_integration_tests
TARGET_P2P_CREATE_NETWORK := run_p2p_create_network_tests
TARGET_EPHEMERAL_PORT_POOL := run_ephemeral_port_pool_tests
TARGET_LDN_NODE_MAPPER := run_ldn_node_mapper_tests
TARGET_LDN_NETWORK_TIMEOUT := run_ldn_network_timeout_tests
TARGET_LDN_PROXY_BUFFER := run_ldn_proxy_buffer_tests
TARGET_LDN_STATE_MACHINE_REAL := run_ldn_state_machine_real_tests
TARGET_LDN_SHARED_STATE_REAL := run_ldn_shared_state_real_tests
TARGET_LDN_CLIENT_PROCESS_MONITOR := run_ldn_client_process_monitor_tests
TARGET_GAME_WHITELIST := run_game_whitelist_tests
TARGET_LDN_CONFIG_SERVICE := run_ldn_config_service_tests
TARGET_CONFIG_IPC_SERVICE_REAL := run_config_ipc_service_real_tests
TARGET_UPNP_PORT_MAPPER := run_upnp_port_mapper_tests
TARGET_DNS_WRAP := run_dns_wrap_tests
TARGET_PROXY_SOCKET := run_proxy_socket_tests
TARGET_P2P_CLIENT_REAL := run_p2p_proxy_client_real_tests
TARGET_P2P_SERVER_REAL := run_p2p_proxy_server_real_tests
TARGET_LDN_MITM_SERVICE := run_ldn_mitm_service_tests
TARGET_LDN_ICOMMUNICATION_REAL := run_ldn_icommunication_real_tests
TARGET_BSD_MITM_SERVICE := run_bsd_mitm_service_tests
TARGET_MAIN := run_main_tests
UPNP_SCENARIOS := alloc_urls_fail alloc_data_fail ok
RUN_UPNP_PORT_MAPPER = for s in $(UPNP_SCENARIOS); do UPNP_SCENARIO=$$s ./$(TARGET_UPNP_PORT_MAPPER) || exit 1; done
# The whitelist is a load-once latch: each scenario runs in its own process.
GAME_WHITELIST_SCENARIOS := open_fail size_fail empty alloc_fail read_fail parse capacity
RUN_GAME_WHITELIST = for s in $(GAME_WHITELIST_SCENARIOS); do WHITELIST_SCENARIO=$$s ./$(TARGET_GAME_WHITELIST) || exit 1; done
TARGET_ALL := run_all_tests

#---------------------------------------------------------------------------------
# Build rules
#---------------------------------------------------------------------------------
.PHONY: all clean test test-protocol test-config test-config-manager test-log test-socket test-tcp-client test-connection-state test-reconnect test-client test-ldn-types test-ldn-state-machine test-ldn-proxy test-ldn-error test-ldn-integration test-overlay test-ipc-config test-config-ipc-service test-shared-state test-packet-dispatcher test-session-handler test-proxy-handler test-handler-integration test-upnp test-p2p-proxy test-p2p-client test-p2p-integration test-p2p-create-network test-ephemeral-port-pool test-ldn-node-mapper test-ldn-network-timeout test-ldn-proxy-buffer test-ldn-state-machine-real test-ldn-shared-state-real test-ldn-client-process-monitor test-game-whitelist test-ldn-config-service test-config-ipc-service-real test-upnp-port-mapper test-dns-wrap test-proxy-socket test-p2p-client-real test-p2p-server-real test-ldn-mitm-service test-ldn-icommunication-real test-bsd-mitm-service coverage coverage-enforce coverage-full-enforce test-main

all: $(TARGET_PROTOCOL) $(TARGET_CONFIG) $(TARGET_CONFIG_MANAGER) $(TARGET_LOG) $(TARGET_SOCKET) $(TARGET_TCP_CLIENT) $(TARGET_CONNECTION_STATE) $(TARGET_RECONNECT) $(TARGET_CLIENT) $(TARGET_LDN_TYPES) $(TARGET_LDN_STATE_MACHINE) $(TARGET_LDN_PROXY) $(TARGET_LDN_ERROR) $(TARGET_LDN_INTEGRATION) $(TARGET_OVERLAY) $(TARGET_IPC_CONFIG) $(TARGET_CONFIG_IPC_SERVICE) $(TARGET_SHARED_STATE) $(TARGET_PACKET_DISPATCHER) $(TARGET_SESSION_HANDLER) $(TARGET_PROXY_HANDLER) $(TARGET_HANDLER_INTEGRATION) $(TARGET_UPNP) $(TARGET_P2P_PROXY) $(TARGET_P2P_CLIENT) $(TARGET_P2P_INTEGRATION) $(TARGET_EPHEMERAL_PORT_POOL) $(TARGET_LDN_NODE_MAPPER) $(TARGET_LDN_NETWORK_TIMEOUT) $(TARGET_LDN_PROXY_BUFFER) $(TARGET_LDN_STATE_MACHINE_REAL) $(TARGET_LDN_SHARED_STATE_REAL) $(TARGET_LDN_CLIENT_PROCESS_MONITOR) $(TARGET_GAME_WHITELIST) $(TARGET_LDN_CONFIG_SERVICE) $(TARGET_CONFIG_IPC_SERVICE_REAL) $(TARGET_UPNP_PORT_MAPPER) $(TARGET_DNS_WRAP) $(TARGET_PROXY_SOCKET) $(TARGET_P2P_CLIENT_REAL) $(TARGET_P2P_SERVER_REAL) $(TARGET_LDN_MITM_SERVICE) $(TARGET_LDN_ICOMMUNICATION_REAL) $(TARGET_BSD_MITM_SERVICE) $(TARGET_MAIN)

# Protocol tests (header-only, no impl needed)
$(TARGET_PROTOCOL): protocol_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Config tests (needs config.cpp impl)
$(TARGET_CONFIG): config_tests.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Config Manager tests (needs config.cpp and config_manager.cpp)
$(TARGET_CONFIG_MANAGER): config_manager_tests.o config_manager.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Log tests (needs log.cpp and config.cpp impl)
$(TARGET_LOG): log_tests.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Socket tests (needs socket.cpp, log.cpp for logging)
$(TARGET_SOCKET): socket_tests.o socket.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# TCP Client tests (needs socket.cpp, tcp_client.cpp, and log.cpp for logging)
# --wrap=setsockopt injects the TCP_NODELAY failure the kernel cannot produce on
# demand (see tcp_client_tests.cpp); the wrapper passes through by default.
$(TARGET_TCP_CLIENT): tcp_client_tests.o tcp_client.o socket.o log.o config.o
	$(CXX) $(LDFLAGS) -Wl,--wrap=setsockopt -o $@ $^

# Connection State tests (needs connection_state.cpp)
$(TARGET_CONNECTION_STATE): connection_state_tests.o connection_state.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Reconnect tests (needs reconnect.cpp)
$(TARGET_RECONNECT): reconnect_tests.o reconnect.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Client tests (needs all network modules and log.cpp for logging)
$(TARGET_CLIENT): client_tests.o client.o tcp_client.o socket.o connection_state.o reconnect.o config.o log.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Types tests (header-only, no impl needed)
$(TARGET_LDN_TYPES): ldn_types_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN State Machine tests (standalone test implementation)
$(TARGET_LDN_STATE_MACHINE): ldn_state_machine_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Proxy tests (header-only, no impl needed)
$(TARGET_LDN_PROXY): ldn_proxy_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Error Handling tests (standalone test implementation)
$(TARGET_LDN_ERROR): ldn_error_handling_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Integration tests (standalone end-to-end tests)
$(TARGET_LDN_INTEGRATION): ldn_integration_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Overlay tests (mocked Switch environment)
$(TARGET_OVERLAY): overlay_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# IPC Config tests (extended config commands)
$(TARGET_IPC_CONFIG): ipc_config_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Config IPC Service tests (ryu:cfg standalone service)
$(TARGET_CONFIG_IPC_SERVICE): config_ipc_service_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# SharedState tests (standalone test implementation)
$(TARGET_SHARED_STATE): shared_state_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Packet Dispatcher tests (needs ldn_packet_dispatcher.cpp)
$(TARGET_PACKET_DISPATCHER): ldn_packet_dispatcher_tests.o ldn_packet_dispatcher.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Session Handler tests (needs ldn_session_handler.cpp)
$(TARGET_SESSION_HANDLER): ldn_session_handler_tests.o ldn_session_handler.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Proxy Handler tests (needs ldn_proxy_handler.cpp + log.o since add_connection
# saturation path now logs via LOG_WARN)
$(TARGET_PROXY_HANDLER): ldn_proxy_handler_tests.o ldn_proxy_handler.o log.o
	$(CXX) $(LDFLAGS) -o $@ $^

# Handler Integration tests (needs all handler implementations)
$(TARGET_HANDLER_INTEGRATION): ldn_handler_integration_tests.o ldn_packet_dispatcher.o ldn_session_handler.o ldn_proxy_handler.o log.o
	$(CXX) $(LDFLAGS) -o $@ $^

# UPnP tests (standalone, no miniupnpc needed for mock tests)
$(TARGET_UPNP): upnp_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# P2P Proxy tests (standalone, tests constants and logic)
$(TARGET_P2P_PROXY): p2p_proxy_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# P2P Proxy Client tests (standalone, tests constants and logic)
$(TARGET_P2P_CLIENT): p2p_proxy_client_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# P2P Integration tests (Story 9.7 - HandleExternalProxy integration)
$(TARGET_P2P_INTEGRATION): p2p_integration_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# P2P CreateNetwork tests (Story 9.8 - CreateNetwork with P2P)
$(TARGET_P2P_CREATE_NETWORK): p2p_create_network_tests.o
	$(CXX) $(LDFLAGS) -o $@ $^

# EphemeralPortPool tests (real bsd/ephemeral_port_pool.cpp, host Stratosphere stand-in)
$(TARGET_EPHEMERAL_PORT_POOL): ephemeral_port_pool_tests.o ephemeral_port_pool.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LdnNodeMapper tests (real ldn/ldn_node_mapper.cpp)
$(TARGET_LDN_NODE_MAPPER): ldn_node_mapper_tests.o ldn_node_mapper.o
	$(CXX) $(LDFLAGS) -o $@ $^

# NetworkTimeout tests (real ldn/ldn_network_timeout.cpp)
$(TARGET_LDN_NETWORK_TIMEOUT): ldn_network_timeout_tests.o ldn_network_timeout.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LdnProxyBuffer tests (real ldn/ldn_proxy_buffer.cpp)
$(TARGET_LDN_PROXY_BUFFER): ldn_proxy_buffer_tests.o ldn_proxy_buffer.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN State Machine (real) tests (real sources)
$(TARGET_LDN_STATE_MACHINE_REAL): ldn_state_machine_real_tests.o ldn_state_machine.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Shared State (real) tests (real sources)
$(TARGET_LDN_SHARED_STATE_REAL): ldn_shared_state_real_tests.o ldn_shared_state.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LDN Client Process Monitor tests (real sources)
$(TARGET_LDN_CLIENT_PROCESS_MONITOR): ldn_client_process_monitor_tests.o ldn_client_process_monitor.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# GameWhitelist tests (real sources)
$(TARGET_GAME_WHITELIST): game_whitelist_tests.o game_whitelist.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# LdnConfigService tests (real sources)
$(TARGET_LDN_CONFIG_SERVICE): ldn_config_service_tests.o ldn_config_service.o ldn_shared_state.o config_manager.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# ryu:cfg ConfigService tests (real sources)
$(TARGET_CONFIG_IPC_SERVICE_REAL): config_ipc_service_real_tests.o config_ipc_service.o ldn_shared_state.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# UpnpPortMapper tests (real sources)
$(TARGET_UPNP_PORT_MAPPER): upnp_port_mapper_tests.o upnp_port_mapper.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# DnsWrap tests (real sources)
# --wrap=malloc lets the test fail the resolver's allocations (see dns_wrap_tests.cpp)
$(TARGET_DNS_WRAP): dns_wrap_tests.o dns_wrap.o log.o config.o
	$(CXX) $(LDFLAGS) -Wl,--wrap=malloc -o $@ $^

# ProxySocket tests (real bsd/proxy_socket.cpp + manager, host Stratosphere stand-in)
$(TARGET_PROXY_SOCKET): proxy_socket_tests.o proxy_socket.o proxy_socket_manager.o ephemeral_port_pool.o log.o config.o
	$(CXX) $(LDFLAGS) -o $@ $^

# P2pProxyClient tests (real p2p/p2p_proxy_client.cpp, loopback host)
# --wrap lets the test inject the failures the kernel cannot produce on demand
# (see p2p_proxy_client_real_tests.cpp); every wrapper passes through by default.
P2P_CLIENT_REAL_WRAPS := -Wl,--wrap=socket,--wrap=setsockopt,--wrap=fcntl,--wrap=connect,--wrap=select,--wrap=getsockopt,--wrap=send,--wrap=recv
$(TARGET_P2P_CLIENT_REAL): p2p_proxy_client_real_tests.o p2p_proxy_client.o log.o config.o
	$(CXX) $(LDFLAGS) $(P2P_CLIENT_REAL_WRAPS) -pthread -o $@ $^

# P2pProxyServer tests (real p2p/p2p_proxy_server.cpp, loopback peers)
# --wrap injects the socket failures the kernel cannot produce on demand
# (see p2p_proxy_server_real_tests.cpp); every wrapper passes through by default.
P2P_SERVER_REAL_WRAPS := -Wl,--wrap=socket,--wrap=bind,--wrap=listen,--wrap=accept,--wrap=poll,--wrap=setsockopt,--wrap=send,--wrap=recv
$(TARGET_P2P_SERVER_REAL): p2p_proxy_server_real_tests.o p2p_proxy_server.o upnp_port_mapper.o log.o config.o
	$(CXX) $(LDFLAGS) $(P2P_SERVER_REAL_WRAPS) -pthread -o $@ $^

# LdnMitMService tests (real ldn/ldn_mitm_service.cpp with the real communication
# service, shared state, whitelist and network stack, all on the host stand-ins)
$(TARGET_LDN_MITM_SERVICE): ldn_mitm_service_tests.o ldn_mitm_service.o ldn_icommunication.o ldn_shared_state.o ldn_client_process_monitor.o ldn_state_machine.o ldn_node_mapper.o ldn_proxy_buffer.o ldn_network_timeout.o game_whitelist.o config_ipc_service.o config_manager.o proxy_socket_manager.o proxy_socket.o ephemeral_port_pool.o p2p_proxy_client.o p2p_proxy_server.o upnp_port_mapper.o client.o tcp_client.o socket.o connection_state.o reconnect.o dns_wrap.o log.o config.o
	$(CXX) $(LDFLAGS) -pthread -o $@ $^

# ICommunicationService tests (real ldn/ldn_icommunication.cpp against a loopback
# fake of the Ryujinx LDN server). The test object is linked LAST: TEST() runs
# each test from a static initializer, and initializers run in link order, so
# the statics of the service sources (mutexes, ...) must be built before it.
$(TARGET_LDN_ICOMMUNICATION_REAL): ldn_icommunication.o ldn_shared_state.o ldn_client_process_monitor.o ldn_state_machine.o ldn_node_mapper.o ldn_proxy_buffer.o ldn_network_timeout.o config_ipc_service.o config_manager.o proxy_socket_manager.o proxy_socket.o ephemeral_port_pool.o p2p_proxy_client.o p2p_proxy_server.o upnp_port_mapper.o client.o tcp_client.o socket.o connection_state.o reconnect.o dns_wrap.o log.o config.o ldn_icommunication_real_tests.o
	$(CXX) $(LDFLAGS) -pthread -o $@ $^

# BsdMitmService tests: bsd/bsd_mitm_service.cpp is its own translation unit,
# reached through the bsd_mitm_service_internal.hpp test seam. bsd_mitm_service.o
# must come BEFORE bsd_mitm_service_tests.o: TEST() runs each test from a static
# initializer, so the service's tracking tables and mutexes must be constructed
# first. The real proxy socket stack is linked, bsd:u is a recording fake. Test
# object last.
$(TARGET_BSD_MITM_SERVICE): bsd_mitm_service.o ldn_shared_state.o game_whitelist.o proxy_socket_manager.o proxy_socket.o ephemeral_port_pool.o log.o config.o bsd_mitm_service_tests.o
	$(CXX) $(LDFLAGS) -pthread -o $@ $^

# Boot tests: main.cpp is its own translation unit, reached through the
# main_internal.hpp test seam. main.o must come BEFORE main_tests.o: TEST()
# runs each test from a static initializer, so main.cpp's server managers and
# heap must be constructed first. The real services it registers are linked;
# the SF server and the libnx boot calls are host stand-ins that record what
# they were given. Test object last.
$(TARGET_MAIN): ldn_mitm_service.o bsd_mitm_service.o ldn_icommunication.o ldn_shared_state.o ldn_client_process_monitor.o ldn_state_machine.o ldn_node_mapper.o ldn_proxy_buffer.o ldn_network_timeout.o game_whitelist.o config_ipc_service.o config_manager.o proxy_socket_manager.o proxy_socket.o ephemeral_port_pool.o p2p_proxy_client.o p2p_proxy_server.o upnp_port_mapper.o client.o tcp_client.o socket.o connection_state.o reconnect.o dns_wrap.o log.o config.o main.o main_instantiations.o main_tests.o
	$(CXX) $(LDFLAGS) -pthread -o $@ $^

# Compile test sources
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Compile the sysmodule entry point as a normal test translation unit.
main.o: ../sysmodule/source/main.cpp ../sysmodule/source/main_internal.hpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Compile implementation sources
config.o: ../sysmodule/source/config/config.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

config_manager.o: ../sysmodule/source/config/config_manager.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

log.o: ../sysmodule/source/debug/log.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

socket.o: ../sysmodule/source/network/socket.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

tcp_client.o: ../sysmodule/source/network/tcp_client.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

connection_state.o: ../sysmodule/source/network/connection_state.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

reconnect.o: ../sysmodule/source/network/reconnect.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

client.o: ../sysmodule/source/network/client.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ephemeral_port_pool.o: ../sysmodule/source/bsd/ephemeral_port_pool.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_node_mapper.o: ../sysmodule/source/ldn/ldn_node_mapper.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_state_machine.o: ../sysmodule/source/ldn/ldn_state_machine.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_network_timeout.o: ../sysmodule/source/ldn/ldn_network_timeout.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_proxy_buffer.o: ../sysmodule/source/ldn/ldn_proxy_buffer.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_shared_state.o: ../sysmodule/source/ldn/ldn_shared_state.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_client_process_monitor.o: ../sysmodule/source/ldn/ldn_client_process_monitor.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

game_whitelist.o: ../sysmodule/source/config/game_whitelist.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_config_service.o: ../sysmodule/source/ldn/ldn_config_service.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

config_ipc_service.o: ../sysmodule/source/config/config_ipc_service.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

upnp_port_mapper.o: ../sysmodule/source/p2p/upnp_port_mapper.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

dns_wrap.o: ../sysmodule/source/network/dns_wrap.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

proxy_socket.o: ../sysmodule/source/bsd/proxy_socket.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

proxy_socket_manager.o: ../sysmodule/source/bsd/proxy_socket_manager.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

p2p_proxy_client.o: ../sysmodule/source/p2p/p2p_proxy_client.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

p2p_proxy_server.o: ../sysmodule/source/p2p/p2p_proxy_server.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

bsd_mitm_service.o: ../sysmodule/source/bsd/bsd_mitm_service.cpp \
	../sysmodule/source/bsd/bsd_mitm_service_internal.hpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_mitm_service.o: ../sysmodule/source/ldn/ldn_mitm_service.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_icommunication.o: ../sysmodule/source/ldn/ldn_icommunication.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_packet_dispatcher.o: ../sysmodule/source/ldn/ldn_packet_dispatcher.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_session_handler.o: ../sysmodule/source/ldn/ldn_session_handler.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

ldn_proxy_handler.o: ../sysmodule/source/ldn/ldn_proxy_handler.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Run all tests
test: $(TARGET_PROTOCOL) $(TARGET_CONFIG) $(TARGET_CONFIG_MANAGER) $(TARGET_LOG) $(TARGET_SOCKET) $(TARGET_TCP_CLIENT) $(TARGET_CONNECTION_STATE) $(TARGET_RECONNECT) $(TARGET_CLIENT) $(TARGET_LDN_TYPES) $(TARGET_LDN_STATE_MACHINE) $(TARGET_LDN_PROXY) $(TARGET_LDN_ERROR) $(TARGET_LDN_INTEGRATION) $(TARGET_OVERLAY) $(TARGET_IPC_CONFIG) $(TARGET_CONFIG_IPC_SERVICE) $(TARGET_SHARED_STATE) $(TARGET_PACKET_DISPATCHER) $(TARGET_SESSION_HANDLER) $(TARGET_PROXY_HANDLER) $(TARGET_HANDLER_INTEGRATION) $(TARGET_UPNP) $(TARGET_P2P_PROXY) $(TARGET_P2P_CLIENT) $(TARGET_P2P_INTEGRATION) $(TARGET_P2P_CREATE_NETWORK) $(TARGET_EPHEMERAL_PORT_POOL) $(TARGET_LDN_NODE_MAPPER) $(TARGET_LDN_NETWORK_TIMEOUT) $(TARGET_LDN_PROXY_BUFFER) $(TARGET_LDN_STATE_MACHINE_REAL) $(TARGET_LDN_SHARED_STATE_REAL) $(TARGET_LDN_CLIENT_PROCESS_MONITOR) $(TARGET_GAME_WHITELIST) $(TARGET_LDN_CONFIG_SERVICE) $(TARGET_CONFIG_IPC_SERVICE_REAL) $(TARGET_UPNP_PORT_MAPPER) $(TARGET_DNS_WRAP) $(TARGET_PROXY_SOCKET) $(TARGET_P2P_CLIENT_REAL) $(TARGET_P2P_SERVER_REAL) $(TARGET_LDN_MITM_SERVICE) $(TARGET_LDN_ICOMMUNICATION_REAL) $(TARGET_BSD_MITM_SERVICE) $(TARGET_MAIN)
	@echo "=== Running Protocol Tests ==="
	./$(TARGET_PROTOCOL)
	@echo ""
	@echo "=== Running Config Tests ==="
	./$(TARGET_CONFIG)
	@echo ""
	@echo "=== Running Config Manager Tests ==="
	./$(TARGET_CONFIG_MANAGER)
	@echo ""
	@echo "=== Running Log Tests ==="
	./$(TARGET_LOG)
	@echo ""
	@echo "=== Running Socket Tests ==="
	./$(TARGET_SOCKET)
	@echo ""
	@echo "=== Running TcpClient Tests ==="
	./$(TARGET_TCP_CLIENT)
	@echo ""
	@echo "=== Running Connection State Tests ==="
	./$(TARGET_CONNECTION_STATE)
	@echo ""
	@echo "=== Running Reconnect Tests ==="
	./$(TARGET_RECONNECT)
	@echo ""
	@echo "=== Running Client Tests ==="
	./$(TARGET_CLIENT)
	@echo ""
	@echo "=== Running LDN Types Tests ==="
	./$(TARGET_LDN_TYPES)
	@echo ""
	@echo "=== Running LDN State Machine Tests ==="
	./$(TARGET_LDN_STATE_MACHINE)
	@echo ""
	@echo "=== Running LDN Proxy Tests ==="
	./$(TARGET_LDN_PROXY)
	@echo ""
	@echo "=== Running LDN Error Handling Tests ==="
	./$(TARGET_LDN_ERROR)
	@echo ""
	@echo "=== Running LDN Integration Tests ==="
	./$(TARGET_LDN_INTEGRATION)
	@echo ""
	@echo "=== Running Overlay Tests ==="
	./$(TARGET_OVERLAY)
	@echo ""
	@echo "=== Running IPC Config Tests ==="
	./$(TARGET_IPC_CONFIG)
	@echo ""
	@echo "=== Running Config IPC Service Tests ==="
	./$(TARGET_CONFIG_IPC_SERVICE)
	@echo ""
	@echo "=== Running SharedState Tests ==="
	./$(TARGET_SHARED_STATE)
	@echo ""
	@echo "=== Running Packet Dispatcher Tests ==="
	./$(TARGET_PACKET_DISPATCHER)
	@echo ""
	@echo "=== Running Session Handler Tests ==="
	./$(TARGET_SESSION_HANDLER)
	@echo ""
	@echo "=== Running Proxy Handler Tests ==="
	./$(TARGET_PROXY_HANDLER)
	@echo ""
	@echo "=== Running Handler Integration Tests ==="
	./$(TARGET_HANDLER_INTEGRATION)
	@echo ""
	@echo "=== Running UPnP Tests ==="
	./$(TARGET_UPNP)
	@echo ""
	@echo "=== Running P2P Proxy Tests ==="
	./$(TARGET_P2P_PROXY)
	@echo ""
	@echo "=== Running P2P Proxy Client Tests ==="
	./$(TARGET_P2P_CLIENT)
	@echo ""
	@echo "=== Running P2P Integration Tests ==="
	./$(TARGET_P2P_INTEGRATION)
	@echo ""
	@echo "=== Running P2P CreateNetwork Tests ==="
	./$(TARGET_P2P_CREATE_NETWORK)
	@echo ""
	@echo "=== Running EphemeralPortPool Tests ==="
	./$(TARGET_EPHEMERAL_PORT_POOL)
	@echo ""
	@echo "=== Running LdnNodeMapper Tests ==="
	./$(TARGET_LDN_NODE_MAPPER)
	@echo ""
	@echo "=== Running NetworkTimeout Tests ==="
	./$(TARGET_LDN_NETWORK_TIMEOUT)
	@echo ""
	@echo "=== Running LdnProxyBuffer Tests ==="
	./$(TARGET_LDN_PROXY_BUFFER)
	@echo ""
	@echo "=== Running LDN State Machine (real) Tests ==="
	./$(TARGET_LDN_STATE_MACHINE_REAL)
	@echo ""
	@echo "=== Running LDN Shared State (real) Tests ==="
	./$(TARGET_LDN_SHARED_STATE_REAL)
	@echo ""
	@echo "=== Running LDN Client Process Monitor Tests ==="
	./$(TARGET_LDN_CLIENT_PROCESS_MONITOR)
	@echo ""
	@echo "=== Running GameWhitelist Tests ==="
	$(RUN_GAME_WHITELIST)
	@echo ""
	@echo "=== Running LdnConfigService Tests ==="
	./$(TARGET_LDN_CONFIG_SERVICE)
	@echo ""
	@echo "=== Running ryu:cfg ConfigService Tests ==="
	./$(TARGET_CONFIG_IPC_SERVICE_REAL)
	@echo ""
	@echo "=== Running UpnpPortMapper Tests ==="
	$(RUN_UPNP_PORT_MAPPER)
	@echo ""
	@echo "=== Running DnsWrap Tests ==="
	./$(TARGET_DNS_WRAP)
	@echo ""
	@echo "=== Running ProxySocket tests (real bsd/proxy_socket.cpp + manager, host Stratosphere stand-in) Tests ==="
	./$(TARGET_PROXY_SOCKET)
	@echo ""
	@echo "=== Running P2pProxyClient tests (real p2p/p2p_proxy_client.cpp, loopback host) ==="
	./$(TARGET_P2P_CLIENT_REAL)
	@echo ""
	@echo "=== Running P2pProxyServer tests (real p2p/p2p_proxy_server.cpp, loopback peers) ==="
	./$(TARGET_P2P_SERVER_REAL)
	@echo ""
	@echo "=== Running LdnMitMService tests (real ldn/ldn_mitm_service.cpp) ==="
	./$(TARGET_LDN_MITM_SERVICE)
	@echo ""
	@echo "=== Running ICommunicationService tests (real ldn/ldn_icommunication.cpp) ==="
	./$(TARGET_LDN_ICOMMUNICATION_REAL)
	@echo ""
	@echo "=== Running BsdMitmService tests (real bsd/bsd_mitm_service.cpp) ==="
	./$(TARGET_BSD_MITM_SERVICE)
	@echo ""
	@echo "=== Running boot tests (real main.cpp) ==="
	./$(TARGET_MAIN)

test-protocol: $(TARGET_PROTOCOL)
	./$(TARGET_PROTOCOL)

test-config: $(TARGET_CONFIG)
	./$(TARGET_CONFIG)

test-config-manager: $(TARGET_CONFIG_MANAGER)
	./$(TARGET_CONFIG_MANAGER)

test-log: $(TARGET_LOG)
	./$(TARGET_LOG)

test-socket: $(TARGET_SOCKET)
	./$(TARGET_SOCKET)

test-tcp-client: $(TARGET_TCP_CLIENT)
	./$(TARGET_TCP_CLIENT)

test-connection-state: $(TARGET_CONNECTION_STATE)
	./$(TARGET_CONNECTION_STATE)

test-reconnect: $(TARGET_RECONNECT)
	./$(TARGET_RECONNECT)

test-client: $(TARGET_CLIENT)
	./$(TARGET_CLIENT)

test-ldn-types: $(TARGET_LDN_TYPES)
	./$(TARGET_LDN_TYPES)

test-ldn-state-machine: $(TARGET_LDN_STATE_MACHINE)
	./$(TARGET_LDN_STATE_MACHINE)

test-ldn-proxy: $(TARGET_LDN_PROXY)
	./$(TARGET_LDN_PROXY)

test-ldn-error: $(TARGET_LDN_ERROR)
	./$(TARGET_LDN_ERROR)

test-ldn-integration: $(TARGET_LDN_INTEGRATION)
	./$(TARGET_LDN_INTEGRATION)

test-overlay: $(TARGET_OVERLAY)
	./$(TARGET_OVERLAY)

test-ipc-config: $(TARGET_IPC_CONFIG)
	./$(TARGET_IPC_CONFIG)

test-config-ipc-service: $(TARGET_CONFIG_IPC_SERVICE)
	./$(TARGET_CONFIG_IPC_SERVICE)

test-shared-state: $(TARGET_SHARED_STATE)
	./$(TARGET_SHARED_STATE)

test-packet-dispatcher: $(TARGET_PACKET_DISPATCHER)
	./$(TARGET_PACKET_DISPATCHER)

test-session-handler: $(TARGET_SESSION_HANDLER)
	./$(TARGET_SESSION_HANDLER)

test-proxy-handler: $(TARGET_PROXY_HANDLER)
	./$(TARGET_PROXY_HANDLER)

test-handler-integration: $(TARGET_HANDLER_INTEGRATION)
	./$(TARGET_HANDLER_INTEGRATION)

test-upnp: $(TARGET_UPNP)
	./$(TARGET_UPNP)

test-p2p-proxy: $(TARGET_P2P_PROXY)
	./$(TARGET_P2P_PROXY)

test-p2p-client: $(TARGET_P2P_CLIENT)
	./$(TARGET_P2P_CLIENT)

test-p2p-integration: $(TARGET_P2P_INTEGRATION)
	./$(TARGET_P2P_INTEGRATION)

test-p2p-create-network: $(TARGET_P2P_CREATE_NETWORK)
	./$(TARGET_P2P_CREATE_NETWORK)

coverage: clean
	$(MAKE) COVERAGE=1 test
	gcov $(TEST_SOURCES)
	@echo "Coverage report generated"

# Enforce minimum coverage threshold (default 80%)
# Requires: gcovr (pip install gcovr)
# Usage: make COVERAGE=1 coverage-enforce
#        make COVERAGE=1 coverage-enforce MIN_COVERAGE=90
MIN_COVERAGE ?= 80

coverage-enforce: coverage
	@echo "=== Checking per-file coverage (minimum $(MIN_COVERAGE)%) ==="
	cd .. && python3 scripts/check-coverage.py --min $(MIN_COVERAGE) --root .

# Full coverage: unit tests + integration tests against Docker LDN server
# Builds everything with --coverage, runs unit tests, then fires up the
# Docker LdnServer and runs integration tests, finally reports per-file
# line coverage for the 5 network source files.
COV_NETWORK_SOURCES := \
	client.cpp \
	tcp_client.cpp \
	connection_state.cpp \
	reconnect.cpp \
	socket.cpp

coverage-full: clean
	@echo "=== Phase 1: Unit tests with coverage ==="
	$(MAKE) COVERAGE=1 test
	@echo ""
	@echo "=== Phase 2: Integration tests with coverage ==="
	$(MAKE) -C integration COV=1 clean all
	cd integration && bash prepare-compose.sh
	docker compose -f integration/docker-compose.yml up -d
	bash integration/wait-for-server.sh localhost 30456 60
	sleep 2
	INTEGRATION_COMPOSE_FILE="$$(pwd)/integration/docker-compose.yml" \
		./integration/run_integration_tests localhost 30456 ; \
		int_exit=$$? ; \
	echo "" ; \
	echo "=== Stopping LdnServer ===" ; \
	docker compose -f integration/docker-compose.yml down -v ; \
	exit $$int_exit

# Full coverage enforcement: unit + integration tests + per-file threshold check
# Requires: Docker (for LdnServer), gcovr (pip install gcovr)
# Usage: make coverage-full-enforce
#        make coverage-full-enforce MIN_COVERAGE=90
coverage-full-enforce: clean
	@echo "=== Phase 1: Unit tests with coverage ==="
	$(MAKE) COVERAGE=1 test
	@echo ""
	@echo "=== Phase 2: Integration tests with coverage ==="
	$(MAKE) -C integration COV=1 clean all
	cd integration && bash prepare-compose.sh
	docker compose -f integration/docker-compose.yml up -d
	bash integration/wait-for-server.sh localhost 30456 60
	sleep 2
	INTEGRATION_COMPOSE_FILE="$$(pwd)/integration/docker-compose.yml" \
		./integration/run_integration_tests localhost 30456 ; \
		int_exit=$$? ; \
	echo "" ; \
	echo "=== Phase 3: Stopping LdnServer ===" ; \
	docker compose -f integration/docker-compose.yml down -v ; \
	test $$int_exit -eq 0
	@echo ""
	@echo "=== Phase 4: Checking per-file coverage (minimum $(MIN_COVERAGE)%) ==="
	cd .. && python3 scripts/check-coverage.py --min $(MIN_COVERAGE) --root .
	@echo ""
	@echo "=== Phase 5: Every line executed by unit or integration tests ==="
	cd .. && python3 scripts/check-coverage-surface.py --root .

clean:
	rm -f *.o $(TARGET_PROTOCOL) $(TARGET_CONFIG) $(TARGET_CONFIG_MANAGER) $(TARGET_LOG) $(TARGET_SOCKET) $(TARGET_TCP_CLIENT) $(TARGET_CONNECTION_STATE) $(TARGET_RECONNECT) $(TARGET_CLIENT) $(TARGET_LDN_TYPES) $(TARGET_LDN_STATE_MACHINE) $(TARGET_LDN_PROXY) $(TARGET_LDN_ERROR) $(TARGET_LDN_INTEGRATION) $(TARGET_OVERLAY) $(TARGET_IPC_CONFIG) $(TARGET_CONFIG_IPC_SERVICE) $(TARGET_SHARED_STATE) $(TARGET_PACKET_DISPATCHER) $(TARGET_SESSION_HANDLER) $(TARGET_PROXY_HANDLER) $(TARGET_HANDLER_INTEGRATION) $(TARGET_UPNP) $(TARGET_P2P_PROXY) $(TARGET_P2P_CLIENT) $(TARGET_P2P_INTEGRATION) $(TARGET_P2P_CREATE_NETWORK) $(TARGET_EPHEMERAL_PORT_POOL) $(TARGET_LDN_NODE_MAPPER) $(TARGET_LDN_NETWORK_TIMEOUT) $(TARGET_LDN_PROXY_BUFFER) $(TARGET_LDN_STATE_MACHINE_REAL) $(TARGET_LDN_SHARED_STATE_REAL) $(TARGET_LDN_CLIENT_PROCESS_MONITOR) $(TARGET_GAME_WHITELIST) $(TARGET_LDN_CONFIG_SERVICE) $(TARGET_CONFIG_IPC_SERVICE_REAL) $(TARGET_UPNP_PORT_MAPPER) $(TARGET_DNS_WRAP) $(TARGET_PROXY_SOCKET) $(TARGET_P2P_CLIENT_REAL) $(TARGET_P2P_SERVER_REAL) $(TARGET_LDN_MITM_SERVICE) $(TARGET_LDN_ICOMMUNICATION_REAL) $(TARGET_BSD_MITM_SERVICE) $(TARGET_MAIN)
	rm -f *.gcno *.gcda *.gcov

#---------------------------------------------------------------------------------
# Dependencies
#---------------------------------------------------------------------------------
main_tests.o: main_tests.cpp ../sysmodule/source/main_internal.hpp

main_instantiations.o: main_instantiations.cpp \
	../sysmodule/source/main_internal.hpp

bsd_mitm_service_tests.o: bsd_mitm_service_tests.cpp \
	../sysmodule/source/bsd/bsd_mitm_service_internal.hpp

protocol_tests.o: protocol_tests.cpp \
	../sysmodule/source/protocol/types.hpp \
	../sysmodule/source/protocol/ryu_protocol.hpp \
	../sysmodule/source/protocol/packet_buffer.hpp

config_tests.o: config_tests.cpp \
	../sysmodule/source/config/config.hpp

config.o: ../sysmodule/source/config/config.cpp \
	../sysmodule/source/config/config.hpp

config_manager_tests.o: config_manager_tests.cpp \
	../sysmodule/source/config/config_manager.hpp \
	../sysmodule/source/config/config.hpp

config_manager.o: ../sysmodule/source/config/config_manager.cpp \
	../sysmodule/source/config/config_manager.hpp \
	../sysmodule/source/config/config.hpp

log_tests.o: log_tests.cpp \
	../sysmodule/source/debug/log.hpp \
	../sysmodule/source/config/config.hpp

log.o: ../sysmodule/source/debug/log.cpp \
	../sysmodule/source/debug/log.hpp \
	../sysmodule/source/config/config.hpp

socket_tests.o: socket_tests.cpp \
	../sysmodule/source/network/socket.hpp

socket.o: ../sysmodule/source/network/socket.cpp \
	../sysmodule/source/network/socket.hpp

tcp_client_tests.o: tcp_client_tests.cpp \
	../sysmodule/source/network/tcp_client.hpp \
	../sysmodule/source/network/socket.hpp \
	../sysmodule/source/protocol/ryu_protocol.hpp \
	../sysmodule/source/protocol/packet_buffer.hpp

tcp_client.o: ../sysmodule/source/network/tcp_client.cpp \
	../sysmodule/source/network/tcp_client.hpp \
	../sysmodule/source/network/socket.hpp \
	../sysmodule/source/protocol/ryu_protocol.hpp \
	../sysmodule/source/protocol/packet_buffer.hpp

connection_state_tests.o: connection_state_tests.cpp \
	../sysmodule/source/network/connection_state.hpp

connection_state.o: ../sysmodule/source/network/connection_state.cpp \
	../sysmodule/source/network/connection_state.hpp

reconnect_tests.o: reconnect_tests.cpp \
	../sysmodule/source/network/reconnect.hpp

reconnect.o: ../sysmodule/source/network/reconnect.cpp \
	../sysmodule/source/network/reconnect.hpp

client_tests.o: client_tests.cpp \
	../sysmodule/source/network/client.hpp \
	../sysmodule/source/network/itcp_client.hpp \
	../sysmodule/source/network/tcp_client.hpp \
	../sysmodule/source/network/connection_state.hpp \
	../sysmodule/source/network/reconnect.hpp \
	mock_tcp_client.hpp

client.o: ../sysmodule/source/network/client.cpp \
	../sysmodule/source/network/client.hpp \
	../sysmodule/source/network/tcp_client.hpp \
	../sysmodule/source/network/connection_state.hpp \
	../sysmodule/source/network/reconnect.hpp

ldn_types_tests.o: ldn_types_tests.cpp \
	../sysmodule/source/protocol/types.hpp

ldn_state_machine_tests.o: ldn_state_machine_tests.cpp

ldn_proxy_tests.o: ldn_proxy_tests.cpp \
	../sysmodule/source/protocol/types.hpp

ldn_error_handling_tests.o: ldn_error_handling_tests.cpp

ldn_integration_tests.o: ldn_integration_tests.cpp

overlay_tests.o: overlay_tests.cpp

ipc_config_tests.o: ipc_config_tests.cpp

config_ipc_service_tests.o: config_ipc_service_tests.cpp

test-ephemeral-port-pool: $(TARGET_EPHEMERAL_PORT_POOL)
	./$(TARGET_EPHEMERAL_PORT_POOL)

test-ldn-node-mapper: $(TARGET_LDN_NODE_MAPPER)
	./$(TARGET_LDN_NODE_MAPPER)

test-ldn-network-timeout: $(TARGET_LDN_NETWORK_TIMEOUT)
	./$(TARGET_LDN_NETWORK_TIMEOUT)

test-ldn-proxy-buffer: $(TARGET_LDN_PROXY_BUFFER)
	./$(TARGET_LDN_PROXY_BUFFER)

test-ldn-state-machine-real: $(TARGET_LDN_STATE_MACHINE_REAL)
	./$(TARGET_LDN_STATE_MACHINE_REAL)

test-ldn-shared-state-real: $(TARGET_LDN_SHARED_STATE_REAL)
	./$(TARGET_LDN_SHARED_STATE_REAL)

test-ldn-client-process-monitor: $(TARGET_LDN_CLIENT_PROCESS_MONITOR)
	./$(TARGET_LDN_CLIENT_PROCESS_MONITOR)

test-game-whitelist: $(TARGET_GAME_WHITELIST)
	$(RUN_GAME_WHITELIST)

test-ldn-config-service: $(TARGET_LDN_CONFIG_SERVICE)
	./$(TARGET_LDN_CONFIG_SERVICE)

test-config-ipc-service-real: $(TARGET_CONFIG_IPC_SERVICE_REAL)
	./$(TARGET_CONFIG_IPC_SERVICE_REAL)

test-upnp-port-mapper: $(TARGET_UPNP_PORT_MAPPER) $(TARGET_DNS_WRAP) $(TARGET_PROXY_SOCKET)
	$(RUN_UPNP_PORT_MAPPER)

test-dns-wrap: $(TARGET_DNS_WRAP) $(TARGET_PROXY_SOCKET)
	./$(TARGET_DNS_WRAP)

test-proxy-socket: $(TARGET_PROXY_SOCKET)
	./$(TARGET_PROXY_SOCKET)

test-p2p-client-real: $(TARGET_P2P_CLIENT_REAL)
	./$(TARGET_P2P_CLIENT_REAL)

test-p2p-server-real: $(TARGET_P2P_SERVER_REAL)
	./$(TARGET_P2P_SERVER_REAL)

test-ldn-mitm-service: $(TARGET_LDN_MITM_SERVICE)
	./$(TARGET_LDN_MITM_SERVICE)

test-ldn-icommunication-real: $(TARGET_LDN_ICOMMUNICATION_REAL) $(TARGET_BSD_MITM_SERVICE)
	./$(TARGET_LDN_ICOMMUNICATION_REAL)

test-bsd-mitm-service: $(TARGET_BSD_MITM_SERVICE)
	./$(TARGET_BSD_MITM_SERVICE)

test-main: $(TARGET_MAIN)
	./$(TARGET_MAIN)
