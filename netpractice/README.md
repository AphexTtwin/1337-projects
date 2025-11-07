# netpractice

## 📖 Project Overview

NetPractice is a network configuration exercise that teaches you the basics of networking through practical exercises. You'll configure small-scale networks to make them functional while learning about TCP/IP addressing, subnetting, routing, and network topology.

## 🎯 Objectives

- Understand TCP/IP addressing
- Master subnetting and subnet masks
- Learn about routing and gateways
- Configure network interfaces
- Understand network topology
- Practice IP address allocation
- Learn about public vs private IP addresses

## 🌐 Key Networking Concepts

### IP Addresses

#### IPv4 Structure
```
192.168.1.1
│   │   │ │
│   │   │ └─ Host ID
│   │   └─── Third Octet
│   └─────── Second Octet
└─────────── First Octet
```

- Each octet: 0-255 (8 bits)
- Total: 32 bits
- Format: `XXX.XXX.XXX.XXX`

#### Private IP Ranges (RFC 1918)
```
Class A: 10.0.0.0    - 10.255.255.255   (10.0.0.0/8)
Class B: 172.16.0.0  - 172.31.255.255   (172.16.0.0/12)
Class C: 192.168.0.0 - 192.168.255.255  (192.168.0.0/16)
```

#### Special Addresses
- `127.0.0.1` - Localhost/Loopback
- `0.0.0.0` - Default route (used in routing tables)
- `255.255.255.255` - Broadcast address

### Subnet Masks

#### Common Subnet Masks

| CIDR | Mask | Hosts | Network Class |
|------|------|-------|---------------|
| /8   | 255.0.0.0 | 16,777,214 | Class A |
| /16  | 255.255.0.0 | 65,534 | Class B |
| /24  | 255.255.255.0 | 254 | Class C |
| /25  | 255.255.255.128 | 126 | Subnet |
| /26  | 255.255.255.192 | 62 | Subnet |
| /27  | 255.255.255.224 | 30 | Subnet |
| /28  | 255.255.255.240 | 14 | Subnet |
| /29  | 255.255.255.248 | 6 | Subnet |
| /30  | 255.255.255.252 | 2 | Point-to-point |
| /32  | 255.255.255.255 | 1 | Single host |

#### Subnet Mask Calculation
```
/24 = 255.255.255.0 = 11111111.11111111.11111111.00000000
/25 = 255.255.255.128 = 11111111.11111111.11111111.10000000
/26 = 255.255.255.192 = 11111111.11111111.11111111.11000000
/27 = 255.255.255.224 = 11111111.11111111.11111111.11100000
```

### Network Address Calculation

#### Example: 192.168.1.130/26

```
IP:      192.168.1.130    = 11000000.10101000.00000001.10000010
Mask:    255.255.255.192  = 11111111.11111111.11111111.11000000
                             ------------------------------------ AND
Network: 192.168.1.128    = 11000000.10101000.00000001.10000000
```

**Results:**
- Network Address: `192.168.1.128`
- First Host: `192.168.1.129`
- Last Host: `192.168.1.190`
- Broadcast: `192.168.1.191`
- Total Hosts: 62

### Routing

#### Routing Table Components
```
Destination     Gateway         Mask            Interface
0.0.0.0         192.168.1.1     0.0.0.0         eth0
192.168.1.0     0.0.0.0         255.255.255.0   eth0
10.0.0.0        192.168.1.254   255.0.0.0       eth0
```

- **Destination**: Target network
- **Gateway**: Next hop router (0.0.0.0 means directly connected)
- **Mask**: Network mask for the destination
- **Interface**: Network interface to use

#### Default Route
```
Destination: 0.0.0.0 (or default)
Mask: 0.0.0.0 (or /0)
Gateway: <router IP>
```
Catches all traffic that doesn't match other routes.

## 🎮 How to Use NetPractice

### Training Interface
1. Open the training interface in a web browser
2. You'll see network diagrams with missing configurations
3. Fill in the missing IP addresses, masks, and routes
4. Click "Check again" to validate your configuration
5. The goal is marked as achieved when all fields are correct

### Configuration Elements

#### Interface Configuration
```
Interface:  eth0
IP Address: 192.168.1.10
Mask:       255.255.255.0  (or /24)
```

#### Routing Configuration
```
Destination: 0.0.0.0
Mask:        0.0.0.0
Next Hop:    192.168.1.1
```

## 🧩 Common Exercises

### Exercise 1: Simple LAN
```
[PC1] ------ [Switch] ------ [PC2]
```
- Assign IP addresses in the same network
- Configure appropriate subnet mask
- Ensure hosts can communicate

### Exercise 2: Two Networks with Router
```
[PC1] ---- [Router] ---- [PC2]
    LAN1           LAN2
```
- Configure different networks on each side
- Set up routing on PCs to reach other network
- Configure router interfaces

### Exercise 3: Multiple Subnets
```
[PC1] --┐
[PC2] --├-- [Switch] -- [Router] -- [Internet]
[PC3] --┘
```
- Subnet a larger network
- Assign IPs from appropriate subnets
- Configure default gateway

## 💡 Problem-Solving Strategy

### Step 1: Identify Network Topology
- How many networks are there?
- What devices are routers/switches/hosts?
- What's connected to what?

### Step 2: Determine IP Address Requirements
- How many hosts per network?
- What subnet mask is needed?
- Are there any given constraints?

### Step 3: Calculate Subnets
```
Example: Need 3 subnets with 50 hosts each

50 hosts → need 6 bits (2^6 = 64 - 2 = 62 usable)
Subnet mask: /26 (255.255.255.192)

From 192.168.1.0/24:
- Subnet 1: 192.168.1.0/26   (192.168.1.1 - 192.168.1.62)
- Subnet 2: 192.168.1.64/26  (192.168.1.65 - 192.168.1.126)
- Subnet 3: 192.168.1.128/26 (192.168.1.129 - 192.168.1.190)
- Subnet 4: 192.168.1.192/26 (192.168.1.193 - 192.168.1.254)
```

### Step 4: Assign IP Addresses
- Assign IPs to interfaces
- Ensure IPs are in the correct subnet
- Avoid network and broadcast addresses
- Don't duplicate IPs

### Step 5: Configure Routing
- Directly connected networks: mask + no gateway needed
- Remote networks: proper mask + gateway IP
- Default route: 0.0.0.0/0 + gateway IP

## 🧪 Common Mistakes to Avoid

### 1. IP Address Conflicts
```
❌ PC1: 192.168.1.10
❌ PC2: 192.168.1.10  # Duplicate!

✅ PC1: 192.168.1.10
✅ PC2: 192.168.1.11
```

### 2. Wrong Subnet
```
❌ PC1: 192.168.1.10/24
❌ PC2: 192.168.2.10/24  # Different network!

✅ PC1: 192.168.1.10/24
✅ PC2: 192.168.1.11/24
```

### 3. Using Network/Broadcast Address
```
For 192.168.1.0/24:
❌ 192.168.1.0    # Network address
❌ 192.168.1.255  # Broadcast address

✅ 192.168.1.1 - 192.168.1.254  # Valid host addresses
```

### 4. Wrong Gateway
```
❌ PC in 192.168.1.0/24 with gateway 192.168.2.1

✅ PC in 192.168.1.0/24 with gateway 192.168.1.1
   (Gateway must be in same network)
```

### 5. Overlapping Subnets
```
❌ Network 1: 192.168.1.0/25  (192.168.1.0 - 192.168.1.127)
❌ Network 2: 192.168.1.64/26 (192.168.1.64 - 192.168.1.127)
   # Overlap!

✅ Network 1: 192.168.1.0/25  (192.168.1.0 - 192.168.1.127)
✅ Network 2: 192.168.1.128/26 (192.168.1.128 - 192.168.1.191)
```

## 📚 Useful Formulas

### Number of Hosts
```
Hosts = 2^(32 - prefix) - 2

/24 → 2^8 - 2  = 254 hosts
/25 → 2^7 - 2  = 126 hosts
/26 → 2^6 - 2  = 62 hosts
/30 → 2^2 - 2  = 2 hosts
```

### Number of Subnets
```
Subnets = 2^(bits borrowed)

From /24 to /26 → 2^2 = 4 subnets
From /24 to /27 → 2^3 = 8 subnets
```

### Quick Subnet Reference
```
/30 = .252 = 4 IPs    (2 usable) - Point-to-point links
/29 = .248 = 8 IPs    (6 usable)
/28 = .240 = 16 IPs   (14 usable)
/27 = .224 = 32 IPs   (30 usable)
/26 = .192 = 64 IPs   (62 usable)
/25 = .128 = 128 IPs  (126 usable)
/24 = .0   = 256 IPs  (254 usable)
```

## ✅ Key Learnings

- TCP/IP addressing fundamentals
- Subnet mask calculation and application
- Network vs host portions of IP addresses
- Routing concepts and default routes
- Network topology understanding
- Binary and decimal conversions
- CIDR notation
- Public vs private IP addresses

## 🎓 Skills

`Networking` `TCP/IP` `Subnetting` `Routing` `IP Addressing` `Network Topology`

## 🔍 Helpful Commands (for real networks)

These commands won't work in the training interface but are useful for real networking:

```bash
# Show network configuration
ifconfig
ip addr show

# Show routing table
route -n
ip route show

# Test connectivity
ping 192.168.1.1
traceroute 8.8.8.8

# DNS lookup
nslookup google.com
dig google.com
```

## 🏁 Success Criteria

- All 10 levels completed
- Understand IP addressing
- Can calculate subnets quickly
- Understand routing fundamentals
- Can troubleshoot network issues
- Pass all validation checks

## 📚 Additional Resources

- RFC 1918 - Private IP addresses
- RFC 791 - Internet Protocol
- Subnet calculator tools
- Binary conversion practice

## 💡 Tips for Success

1. **Practice Binary**: Understanding binary makes subnetting easier
2. **Draw It Out**: Sketch network diagrams to visualize
3. **Use Calculators**: Online subnet calculators for verification
4. **Start Simple**: Master simple networks before complex ones
5. **Check Your Work**: Always validate each step
6. **Memorize Common Masks**: Know /24, /25, /26, /27, /30 by heart

---

**Note**: NetPractice is a practical way to learn networking fundamentals. These concepts are essential for any system administrator or network engineer!
