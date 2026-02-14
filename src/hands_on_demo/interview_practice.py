#!/usr/bin/env python3
"""
AUTOSAR E-Powertrain Interview Practice Session
Interactive preparation for February 10, 2026 interview
Run this tonight to practice common scenarios!
"""

import time
import random
import os
import subprocess

def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

def countdown(seconds, message):
    """Countdown timer for practice sessions"""
    print(f"\n⏰ {message}")
    for i in range(seconds, 0, -1):
        print(f"\r{i} seconds remaining...", end='', flush=True)
        time.sleep(1)
    print("\n🔔 TIME!")

def practice_demo_opening():
    """Practice the demo opening"""
    print("="*60)
    print("🎯 PRACTICE: DEMO OPENING")
    print("="*60)
    
    print("\n📝 Your script:")
    print("'I'd like to demonstrate my E-Powertrain AUTOSAR expertise with working code'")
    print("'Let me show you a complete integration that I've implemented...'")
    
    input("\n🎤 Press Enter when ready to practice...")
    countdown(60, "Practice your opening (60 seconds)")
    
    print("\n✅ Good! Now let's test your demo compilation...")
    return True

def practice_scenario_responses():
    """Practice common interview scenarios"""
    scenarios = [
        {
            "scenario": "🚗 Motor torque ripple at 60Hz during highway driving",
            "key_points": ["SVPWM frequency analysis", "20kHz switching", "sector calculation", "dead-time optimization"],
            "demo_option": "Option 1 - MCAL PWM Motor Control"
        },
        {
            "scenario": "⚡ Battery cell voltage spike causing safety concern", 
            "key_points": ["<10ms response time", "CDD bypass normal layers", "contactor sequence", "ISO 26262 ASIL-D"],
            "demo_option": "Option 2 - CDD Battery Safety"
        },
        {
            "scenario": "💾 ECU bricked after failed OTA update",
            "key_points": ["UDS services 0x34/36/37", "Memory layout validation", "Recovery procedure", "Flash sector alignment"], 
            "demo_option": "Option 3 - Vector Bootloader"
        },
        {
            "scenario": "🐛 Intermittent PWM spikes only during highway driving",
            "key_points": ["Heisenbug analysis", "Layer-by-layer debugging", "EMI considerations", "Race condition detection"],
            "demo_option": "Option 4 - Systematic Debugging"
        }
    ]
    
    print("\n" + "="*60)
    print("🎯 PRACTICE: SCENARIO RESPONSES")  
    print("="*60)
    
    for i, scenario in enumerate(scenarios, 1):
        print(f"\n📋 SCENARIO {i}:")
        print(f"   {scenario['scenario']}")
        print(f"🎯 Demo: {scenario['demo_option']}")
        print(f"📝 Key points to cover: {', '.join(scenario['key_points'])}")
        
        input(f"\n🎤 Press Enter when ready to practice scenario {i}...")
        countdown(120, f"Practice scenario {i} response (2 minutes)")
        
        rating = input("\n⭐ Rate your confidence (1-5): ")
        if int(rating) < 4:
            print("💡 Tip: Review the detailed scenario in INTERVIEW_QA_SCENARIOS.md")
        print()

def practice_rapid_fire():
    """Practice rapid fire technical questions"""
    questions = [
        {"q": "Why AUTOSAR for E-Powertrain?", "key": "Standardization, scalability, vendor independence, safety certification"},
        {"q": "SVPWM vs standard PWM?", "key": "Higher efficiency, lower harmonics, 6-sector algorithm, Clarke-Park transforms"},
        {"q": "CDD vs BSW trade-offs?", "key": "Speed vs standardization, safety-critical vs normal functions"},
        {"q": "CAN-FD advantages in EV?", "key": "5Mbps vs 1Mbps, 64-byte frames, sensor fusion data"},
        {"q": "ISO 26262 ASIL levels?", "key": "Battery ASIL-D, Motor ASIL-C, systematic safety analysis"},
        {"q": "Vector tool integration challenges?", "key": "BSW vs vendor MCAL, abstraction layer needed"},
        {"q": "Real-time motor control timing?", "key": "100μs loop, high-priority task, memory pre-allocation"},
        {"q": "E2E protection mechanisms?", "key": "Counter, checksum, alive monitoring for signal integrity"},
        {"q": "Multi-core AUTOSAR strategy?", "key": "Core affinity, memory protection, interrupt distribution"},
        {"q": "Production validation process?", "key": "HIL testing, EMI chamber, thermal cycling, field validation"}
    ]
    
    print("\n" + "="*60)
    print("🎯 PRACTICE: RAPID FIRE QUESTIONS")
    print("="*60)
    print("📝 You have 30 seconds per question")
    
    input("\n🎤 Press Enter when ready for rapid fire...")
    
    random.shuffle(questions)
    for i, qa in enumerate(questions[:5], 1):  # Practice 5 random questions
        print(f"\n❓ QUESTION {i}: {qa['q']}")
        countdown(30, "Answer time (30 seconds)")
        print(f"\n✅ Key points: {qa['key']}")
        
        confidence = input("⭐ Confidence level (1-5): ")
        if int(confidence) < 4:
            print("💡 Review this topic in your cheat sheet!")
        time.sleep(1)

def practice_c_fundamentals():
    """Practice C programming fundamental questions"""
    c_questions = [
        {"q": "Explain double pointer with automotive example", "key": "int **ptr points to pointer, use for register tables"},
        {"q": "Function pointer for CAN message callbacks", "key": "typedef void (*CAN_Callback_t)(uint32_t id, uint8_t *data)"},
        {"q": "Const pointer vs pointer to const", "key": "int * const (fixed pointer), const int * (readonly data)"},
        {"q": "Reverse integer with overflow check", "key": "Check INT_MAX/10 before multiply, handle negative"},
        {"q": "Reverse array in-place", "key": "Two pointers, swap start/end, O(1) space"},
        {"q": "Static vs auto storage class", "key": "Static persists, auto on stack, extern global linkage"},
        {"q": "Register storage for motor control", "key": "Hint for CPU register, time-critical calculations"},
        {"q": "Prevent dangling pointers", "key": "Initialize to NULL, validate before use, static for persistence"},
        {"q": "CAN message endianness conversion", "key": "Byte order reversal with bit shifting"},
        {"q": "Thread-safe static variables", "key": "Critical sections, initialization once, persistent state"}
    ]
    
    print("\n" + "="*60)
    print("🎯 PRACTICE: C PROGRAMMING FUNDAMENTALS")
    print("="*60)
    print("📝 Focus: Pointers, algorithms, storage classes (30s each)")
    
    input("\n🎤 Press Enter when ready for C fundamentals...")
    
    random.shuffle(c_questions)
    for i, qa in enumerate(c_questions[:7], 1):  # Practice 7 questions
        print(f"\n❓ C QUESTION {i}: {qa['q']}")
        countdown(30, "Answer time (30 seconds)")
        print(f"\n✅ Key points: {qa['key']}")
        
        confidence = input("⭐ Confidence level (1-5): ")
        if int(confidence) < 4:
            print("💡 Review C_PROGRAMMING_INTERVIEW_QA.md!")
        time.sleep(1)
    
    print("\n" + "="*60)
    print("🎯 PRACTICE: RAPID FIRE QUESTIONS")
    print("="*60)
    print("📝 You have 30 seconds per question")
    
    input("\n🎤 Press Enter when ready for rapid fire...")
    
    random.shuffle(questions)
    for i, qa in enumerate(questions[:5], 1):  # Practice 5 random questions
        print(f"\n❓ QUESTION {i}: {qa['q']}")
        countdown(30, "Answer time (30 seconds)")
        print(f"\n✅ Key points: {qa['key']}")
        
        confidence = input("⭐ Confidence level (1-5): ")
        if int(confidence) < 4:
            print("💡 Review this topic in your cheat sheet!")
        time.sleep(1)

def run_demo_test():
    """Test the actual demo compilation and run"""
    print("\n" + "="*60)
    print("🎯 PRACTICE: DEMO EXECUTION TEST")
    print("="*60)
    
    print("\n🔨 Testing compilation...")
    try:
        # Try to run the quick compile script
        result = subprocess.run(['QUICK_COMPILE.bat'], 
                              cwd=r'C:\Workspace Embedded\src\hands_on_demo',
                              shell=True, capture_output=True, text=True, timeout=30)
        
        if result.returncode == 0:
            print("✅ Compilation successful!")
            
            # Try to run the demo with automatic exit
            print("\n🎮 Testing demo execution...")
            demo_result = subprocess.run(['echo', '0', '|', 'interview_demo.exe'],
                                       cwd=r'C:\Workspace Embedded\src\hands_on_demo', 
                                       shell=True, capture_output=True, text=True, timeout=10)
            
            if demo_result.returncode == 0:
                print("✅ Demo runs successfully!")
                print("🎯 You're ready for tomorrow!")
            else:
                print("⚠️ Demo execution issue - have backup plan ready")
        else:
            print("❌ Compilation failed - review source code")
            print("🔧 Backup plan: Show source code files directly")
            
    except Exception as e:
        print(f"⚠️ Test failed: {e}")
        print("🔧 Backup plan: Show source code files directly during interview")

def final_checklist():
    """Final preparation checklist"""
    print("\n" + "="*60)
    print("✅ FINAL PREPARATION CHECKLIST")
    print("="*60)
    
    checklist = [
        "Demo compiles and runs successfully",
        "Reviewed INTERVIEW_QA_SCENARIOS.md for detailed answers", 
        "Studied C_PROGRAMMING_INTERVIEW_QA.md for fundamentals",
        "Memorized QUICK_CHEAT_SHEET.md key points",
        "Practiced 60-second demo opening",
        "Can explain SVPWM algorithm confidently", 
        "Know safety-critical CDD implementation benefits",
        "Understand Vector bootloader UDS services",
        "Can describe systematic debugging approach",
        "Comfortable with pointer/algorithm/storage class questions",
        "Prepared backup plan if demo fails (show source code)",
        "Set alarm for 10:30 AM demo test tomorrow"
    ]
    
    print("\n📋 Mark each item as complete:")
    completed = 0
    for i, item in enumerate(checklist, 1):
        response = input(f"{i:2}. {item} [Y/n]: ").lower()
        if response != 'n':
            completed += 1
            print("    ✅")
        else:
            print("    ❌ - Review this before tomorrow!")
    
    print(f"\n🎯 Completion: {completed}/{len(checklist)} ({int(100*completed/len(checklist))}%)")
    
    if completed >= 8:
        print("🎉 EXCELLENT! You're ready for tomorrow's interview!")
    elif completed >= 6:
        print("👍 GOOD! Review the incomplete items tonight.")
    else:
        print("⚠️ NEEDS WORK! Focus on the incomplete items.")

def main():
    """Main practice session"""
    clear_screen()
    print("🚗⚡ AUTOSAR E-POWERTRAIN INTERVIEW PRACTICE")
    print("=" * 50)
    print("📅 Interview: February 10, 2026 | 11AM-12PM EST")
    print("🎯 Position: Senior AUTOSAR Integration Engineer")
    print("=" * 50)
    
    while True:
        print("\n📚 PRACTICE MENU:")
        print("1. 🎤 Demo Opening Practice (60s)")
        print("2. 📋 Scenario Response Practice")  
        print("3. ⚡ Rapid Fire Questions")
        print("4. 🔗 C Programming Fundamentals")
        print("5. 🎮 Demo Execution Test")
        print("6. ✅ Final Preparation Checklist")
        print("0. 🚪 Exit Practice Session")
        
        choice = input("\n🎯 Select practice module (0-6): ").strip()
        
        if choice == '1':
            practice_demo_opening()
        elif choice == '2':
            practice_scenario_responses()
        elif choice == '3':
            practice_rapid_fire()
        elif choice == '4':
            practice_c_fundamentals()
        elif choice == '5':
            run_demo_test()
        elif choice == '6':
            final_checklist()
        elif choice == '0':
            print("\n🎯 Practice complete! You've got this tomorrow!")
            print("⏰ Remember: Final demo test at 10:30 AM")
            break
        else:
            print("❌ Invalid choice. Please select 0-6.")
        
        input("\nPress Enter to continue...")
        clear_screen()

if __name__ == "__main__":
    main()