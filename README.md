cd ~/Desktop/CodeAlpha_Banking_System

cat > README.md << 'EOF'
# 🏦 Banking System

## 📋 Overview
A comprehensive C++ banking system that demonstrates Object-Oriented Programming concepts with customer management, multiple account types, and complete transaction processing.

## ✨ Features

### 👤 Customer Management
- ✅ Register new customers with name, email, and phone
- ✅ Secure login with unique Customer ID
- ✅ View complete customer information

### 💳 Account Management
- ✅ Multiple account types: **SAVINGS**, **CURRENT**, **BUSINESS**
- ✅ Create multiple accounts per customer
- ✅ Unique account numbers generated automatically
- ✅ Real-time balance tracking

### 💰 Transactions
- ✅ **Deposit** money to any account
- ✅ **Withdraw** money with balance validation
- ✅ **Transfer** money between different customers
- ✅ Complete transaction history with timestamps
- ✅ Transaction ID for every operation

## 🚀 How to Compile & Run

### Prerequisites
- Linux/Unix/Mac/Windows with GCC compiler
- C++11 or later

### Compilation
```bash
g++ banking_system.cpp -o bank
