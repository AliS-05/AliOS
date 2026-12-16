#ifndef DHCP_H
#define DHCP_H

//#include <core/structures.h>

struct dhcp_packet {
	uint8_t opcode;
	uint8_t hardware_type;
	uint8_t hardware_length;
	uint8_t hop_count;
	uint32_t transaction_id; //set by client, used to match requests and replies
	uint16_t num_seconds; //time elapsed since client started booting
	uint16_t flags; 
	uint32_t client_ip; //should be 0 during discovery
	uint32_t assigned_ip; //ie the address leased by the server to the client
	uint32_t server_ip; //ip of dchp server
	uint32_t gateway_ip; //ip of dhcp relay agent, *not default gateway*
	uint8_t client_hardware_address[16]; //clients mac address
	uint8_t server_name[64];
	uint8_t boot_file_name[128];
	uint32_t magic_cookie;
	uint8_t options[64]; 
} __attribute__ ((packed));

void send_dhcp_request(struct dhcp_packet* accepted_packet);
void handle_dhcp_offer(struct dhcp_packet* offer_packet);
void discover_dhcp_broadcast();
void handle_dhcp(struct udp_header* udp_header);

#endif
