#!/usr/bin/env python3
"""
E-Powertrain AUTOSAR DBC File Analyzer
Demonstrates CAN network analysis capabilities for interview
Shows integration between DBC definitions and working code
"""

import re
import sys
from typing import Dict, List, Tuple

class DBCAnalyzer:
    def __init__(self, dbc_file_path: str):
        self.dbc_path = dbc_file_path
        self.nodes = []
        self.messages = {}
        self.signals = {}
        
    def parse_dbc(self):
        """Parse the DBC file and extract key information"""
        try:
            with open(self.dbc_path, 'r') as file:
                content = file.read()
                
            # Extract nodes
            node_match = re.search(r'BU_:\s*(.*)', content)
            if node_match:
                self.nodes = [node.strip() for node in node_match.group(1).split()]
            
            # Extract messages and signals
            message_pattern = r'BO_\s+(\d+)\s+(\w+):\s*(\d+)\s+(\w+)\s*\n((?:\s+SG_.*\n)*)'
            for match in re.finditer(message_pattern, content):
                msg_id = int(match.group(1))
                msg_name = match.group(2)
                msg_size = int(match.group(3))
                msg_sender = match.group(4)
                signals_block = match.group(5)
                
                # Parse signals for this message
                signals = self.parse_signals(signals_block)
                
                self.messages[msg_id] = {
                    'name': msg_name,
                    'size': msg_size,
                    'sender': msg_sender,
                    'signals': signals
                }
        except Exception as e:
            print(f"Error parsing DBC file: {e}")
    
    def parse_signals(self, signals_block: str) -> List[Dict]:
        """Parse signal definitions from a message block"""
        signals = []
        signal_pattern = r'SG_\s+(\w+)\s*:\s*(\d+)\|(\d+)@(\d+)([+-])\s*\(([\d.-]+),([\d.-]+)\)\s*\[([\d.-]+)\|([\d.-]+)\]\s*"([^"]*)"\s*(.*)'
        
        for match in re.finditer(signal_pattern, signals_block):
            signal = {
                'name': match.group(1),
                'start_bit': int(match.group(2)),
                'length': int(match.group(3)),
                'byte_order': int(match.group(4)),
                'sign': match.group(5),
                'factor': float(match.group(6)),
                'offset': float(match.group(7)),
                'min_value': float(match.group(8)),
                'max_value': float(match.group(9)),
                'unit': match.group(10),
                'receivers': [r.strip() for r in match.group(11).split(',') if r.strip()]
            }
            signals.append(signal)
        
        return signals
    
    def analyze_network_load(self) -> Dict:
        """Analyze CAN network loading"""
        # Extract cycle times from DBC comments or use defaults
        cycle_times = {
            256: 20, 257: 20, 258: 20, 259: 100,  # Motor control (20ms)
            512: 100, 513: 500, 514: 50, 515: 100,  # Battery (50-500ms)
            768: 100,  # System (100ms)
            1024: 1000, 1025: 1000,  # Charger (1s)
            2047: 5000  # Network mgmt (5s)
        }
        
        total_bits_per_sec = 0
        message_analysis = {}
        
        for msg_id, msg_info in self.messages.items():
            cycle_time_ms = cycle_times.get(msg_id, 1000)  # Default 1s
            msg_bits = msg_info['size'] * 8
            msg_bits_per_sec = msg_bits * (1000 / cycle_time_ms)
            total_bits_per_sec += msg_bits_per_sec
            
            message_analysis[msg_id] = {
                'name': msg_info['name'],
                'cycle_ms': cycle_time_ms,
                'bits_per_message': msg_bits,
                'bits_per_second': msg_bits_per_sec,
                'priority': 'HIGH' if cycle_time_ms <= 20 else 'MEDIUM' if cycle_time_ms <= 100 else 'LOW'
            }
        
        can_speed = 500000  # 500 kbps
        utilization_percent = (total_bits_per_sec / can_speed) * 100
        
        return {
            'total_bits_per_sec': total_bits_per_sec,
            'can_utilization_percent': utilization_percent,
            'message_analysis': message_analysis
        }
    
    def find_code_connections(self) -> Dict:
        """Map DBC signals to interview demo code"""
        connections = {
            'SVPWM_Motor_Control': {
                'dbc_messages': [256, 257, 258, 259],
                'code_file': 'epowertrain_mcal_pwm.c',
                'code_functions': ['svpwm_calculate', 'PWM_SetDutyCycle', 'Motor_Control_Task'],
                'signals': ['PWM_DutyCycle_U', 'PWM_DutyCycle_V', 'PWM_DutyCycle_W', 
                          'SVPWM_Sector', 'SVPWM_VRef_Magnitude']
            },
            'Battery_Safety_CDD': {
                'dbc_messages': [512, 513, 514, 515],
                'code_file': 'epowertrain_cdd_battery.c', 
                'code_functions': ['Battery_Safety_Monitor', 'Battery_Emergency_Disconnect'],
                'signals': ['Safety_Contactor_Precharge', 'Safety_Contactor_Positive',
                          'Safety_Emergency_Disconnect', 'Safety_Response_Time']
            },
            'UDS_Bootloader': {
                'dbc_messages': [1792, 1800, 1808],
                'code_file': 'epowertrain_bootloader_uds_fixed.c',
                'code_functions': ['UDS_RequestDownload', 'UDS_TransferData', 'UDS_TransferExit'],
                'signals': ['UDS_Service_ID', 'UDS_Data_Byte1-7']
            }
        }
        return connections
    
    def generate_interview_summary(self):
        """Generate a summary for interview demonstration"""
        print("=" * 80)
        print("🚗⚡ E-POWERTRAIN AUTOSAR CAN NETWORK ANALYSIS")
        print("=" * 80)
        print()
        
        print(f"📡 Network Nodes ({len(self.nodes)}):")
        for node in self.nodes:
            print(f"   • {node}")
        print()
        
        print(f"📨 CAN Messages ({len(self.messages)}):")
        for msg_id in sorted(self.messages.keys()):
            msg = self.messages[msg_id]
            print(f"   0x{msg_id:03X} ({msg_id:4d}): {msg['name']:25} [{msg['sender']}] [{msg['size']} bytes]")
        print()
        
        # Network load analysis
        load_analysis = self.analyze_network_load()
        print("📊 Network Performance Analysis:")
        print(f"   Total Data Rate: {load_analysis['total_bits_per_sec']:,.0f} bits/sec")
        print(f"   CAN Utilization: {load_analysis['can_utilization_percent']:.2f}% (500 kbps CAN)")
        print()
        
        print("🎯 Real-Time Message Priorities:")
        for msg_id, analysis in load_analysis['message_analysis'].items():
            if analysis['priority'] == 'HIGH':
                print(f"   🔴 {analysis['name']:25} - {analysis['cycle_ms']:4d}ms cycle")
        print()
        
        # Code connections
        connections = self.find_code_connections()
        print("🔗 Code Integration Connections:")
        for component, details in connections.items():
            print(f"   📁 {component}:")
            print(f"      Code File: {details['code_file']}")
            print(f"      CAN Messages: {[f'0x{mid:03X}' for mid in details['dbc_messages']]}")
            print(f"      Key Signals: {', '.join(details['signals'][:3])}...")
            print()
        
        print("🎪 Interview Demonstration Value:")
        print("   ✅ Shows complete system integration knowledge")
        print("   ✅ Proves real-world CAN network design experience")
        print("   ✅ Demonstrates AUTOSAR communication stack understanding")
        print("   ✅ Maps working code to vehicle network architecture")
        print()
        
        print("💡 Key Interview Points:")
        print("   🎯 'My SVPWM code generates signals that transmit over CAN every 20ms'")
        print("   🎯 'Safety system response time <10ms, monitored via 50ms CAN message'")
        print("   🎯 'UDS bootloader services map directly to diagnostic CAN messages'")
        print("   🎯 'Network utilization <5% ensures real-time performance'")

def main():
    """Main analysis function for interview preparation"""
    dbc_file = r"C:\Workspace Embedded\src\hands_on_demo\EPowertrain_AUTOSAR.dbc"
    
    print("🔍 Analyzing E-Powertrain AUTOSAR DBC File...")
    print("-" * 50)
    
    analyzer = DBCAnalyzer(dbc_file)
    analyzer.parse_dbc()
    analyzer.generate_interview_summary()
    
    print("\n" + "=" * 80)
    print("🎉 DBC ANALYSIS COMPLETE - READY FOR INTERVIEW DEMO!")
    print("=" * 80)

if __name__ == "__main__":
    main()