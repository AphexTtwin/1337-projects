# Born2beroot

## 📖 Project Overview

Born2beroot is a system administration project that introduces you to virtualization, operating systems, and security configuration. You'll set up your first server following strict rules and security guidelines.

## 🎯 Objectives

- Set up a virtual machine from scratch
- Install and configure a minimal operating system (Debian or Rocky Linux)
- Implement strong security policies
- Configure system services
- Understand partitioning and LVM
- Learn about sudo, SSH, and firewall configuration
- Implement password policies and user management

## 🖥️ VM Configuration Requirements

### Operating System
- **Choice**: Debian (latest stable) or Rocky Linux
- **Recommendation**: Debian for beginners
- **Installation**: Minimal installation (no GUI)

### Partitioning
- Use **LVM** (Logical Volume Manager)
- Create encrypted partitions
- Specific partition structure:
  - `/` (root)
  - `/home`
  - `/var`
  - `/tmp`
  - swap

### System Configuration
- Hostname: `your_login42`
- Strong password policy
- Sudo configuration with strict rules
- SSH on port 4242 only
- UFW/firewalld firewall configured

## 🔐 Security Requirements

### Password Policy
```bash
# Password expiration
- Password expires every 30 days
- Minimum days before password change: 2
- Warning 7 days before expiration

# Password strength
- Minimum 10 characters
- Must contain uppercase letter
- Must contain lowercase letter  
- Must contain number
- Maximum 3 consecutive identical characters
- Must not contain username
- Must have at least 7 characters that are not part of former password (except root)
```

Configuration file: `/etc/login.defs` and `/etc/security/pwquality.conf`

### Sudo Configuration
```bash
# Sudo rules
- Authentication limited to 3 attempts for wrong password
- Custom error message for wrong password
- Each sudo action archived (inputs and outputs)
- TTY mode enabled
- Restricted sudo paths
```

Configuration file: `/etc/sudoers` (edit with `visudo`)

### SSH Configuration
```bash
# SSH requirements
- SSH service on port 4242 only
- Root login via SSH disabled
- Password authentication enabled
```

Configuration file: `/etc/ssh/sshd_config`

### Firewall
```bash
# Debian
ufw status
ufw allow 4242

# Rocky
firewall-cmd --list-all
firewall-cmd --add-port=4242/tcp --permanent
```

## 🛠️ Setup Steps

### 1. Virtual Machine Creation
- Download Debian/Rocky ISO
- Create VM in VirtualBox/UTM
- Allocate appropriate resources (1GB RAM, 8GB+ disk)

### 2. OS Installation
- Boot from ISO
- Follow installation wizard
- Set up encrypted LVM partitions
- Configure network
- Create user accounts

### 3. System Configuration
```bash
# Update system
apt update && apt upgrade  # Debian
dnf update                 # Rocky

# Install sudo
apt install sudo           # Debian
dnf install sudo           # Rocky

# Install and configure SSH
apt install openssh-server # Debian
dnf install openssh-server # Rocky
systemctl enable ssh
systemctl start ssh

# Install and configure firewall
apt install ufw            # Debian
dnf install firewalld      # Rocky
```

### 4. Security Hardening
- Configure password policies
- Set up sudo rules
- Modify SSH configuration
- Enable and configure firewall
- Create user groups

### 5. Monitoring Script
Create a `monitoring.sh` script that displays system information every 10 minutes:
```bash
#!/bin/bash
# System information to display:
- Architecture and kernel version
- Physical and virtual processors
- Available RAM and usage percentage
- Available disk space and usage percentage
- CPU load percentage
- Last boot date and time
- LVM status
- Active connections count
- Number of users logged in
- Server IP address and MAC address
- Number of sudo commands executed
```

Set up cron job:
```bash
sudo crontab -e
*/10 * * * * /path/to/monitoring.sh | wall
```

## 📋 Required Commands

You should know these commands for evaluation:
```bash
# System
uname -a                    # System information
hostnamectl                 # Hostname info
lsblk                       # Block devices (partitions)

# Users and groups  
cat /etc/passwd            # List users
cat /etc/group             # List groups
getent group groupname     # Group members
id username                # User information

# Password policy
cat /etc/login.defs        # Password aging
cat /etc/security/pwquality.conf  # Password quality

# Sudo
sudo -V                    # Sudo version
cat /etc/sudoers          # Sudo rules (need sudo)

# SSH
systemctl status ssh       # SSH service status
cat /etc/ssh/sshd_config  # SSH configuration

# Firewall
ufw status                 # UFW status (Debian)
firewall-cmd --list-all   # Firewalld status (Rocky)

# Services
systemctl list-units --type=service  # List services
```

## 🧪 Testing & Evaluation

### Before Defense
1. Take a snapshot of your VM
2. Test all configurations
3. Verify monitoring script works
4. Practice explaining your choices
5. Test connecting via SSH: `ssh username@localhost -p 4242`

### During Defense
Be prepared to:
- Explain what a virtual machine is
- Explain your choice of OS
- Explain the difference between aptitude and apt
- Explain what SELinux/AppArmor is
- Demonstrate partition setup
- Show sudo configuration
- Create a new user and add to groups
- Explain password policy
- Configure hostname
- Add/remove firewall rules
- Explain the monitoring script

## ✅ Key Learnings

- Virtual machine management
- Linux system administration
- Security best practices
- User and group management
- Service configuration
- Firewall setup
- Shell scripting
- System monitoring
- Partition management with LVM

## 🎓 Skills

`System Administration` `Linux` `Security` `Virtualization` `SSH` `Firewall` `Shell Scripting`

## 📚 Useful Resources

- Debian documentation: https://www.debian.org/doc/
- Rocky Linux documentation: https://docs.rockylinux.org/
- Linux command manual: `man command_name`
- VirtualBox documentation

## 🔍 Common Issues

- **SSH connection refused**: Check SSH service status and port configuration
- **Sudo not working**: Verify user is in sudo group
- **Firewall blocking**: Check firewall rules allow port 4242
- **Can't login**: Verify user exists and password is correct
- **Monitoring script not running**: Check cron configuration

---

**Note**: Save your signature file for submission: `shasum your_vm.vdi` or `sha1sum your_vm.vdi`
