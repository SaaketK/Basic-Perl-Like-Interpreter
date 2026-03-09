//
// Created by Saaket Kulkarni on 12/3/25.
//

#include "val.h"
#include <iostream>
#include <string>
#include <cmath>
#include <sstream> 

Value Value::operator*(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {}; 
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};   
        }
    }
    else {
        return {};   
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};
        }
    }
    else {
        return {};
    }

    return {left * right};
}

Value Value::operator<(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};
        }
    }
    else {
        return {};
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};
        }
    }
    else {
        return {};
    }
    if (left < right) {
        return Value(true);
    }
    return Value(false);
}

Value Value::Catenate(const Value& op) const {
    if (IsErr() || op.IsErr()) {
        return {};
    }

    std::string left, right;

    // Convert left operand
    if (IsString()) {
        left = GetString();
    } else if (IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << GetNum();
        left = ss.str();
    } else {
        return {};
    }

    // Convert right operand (op)
    if (op.IsString()) {
        right = op.GetString();
    } else if (op.IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << op.GetNum();
        right = ss.str();
    } else {
        return {};
    }

    return {left + right};
}

Value Value::Repeat(const Value& oper) const{
    if (IsErr() || oper.IsErr()) {
        return {};
    }

    std::string strLeft, strRight;

    //Left Operand
    if (IsString()) {
        strLeft = GetString();
    } else if (IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << GetNum();
        strLeft = ss.str();
    } else {
        return {};
    }

    //Right Operand
    double counts = 0.0;

    if (oper.IsNum()) {
        counts = oper.GetNum();
    } else if (oper.IsString()) {
        try {
            counts = std::stod(oper.GetString());
        } catch (...) {
            return {};
        }
    } else {
        return {};
    }

    int count = static_cast<int>(counts);

    // Check for Negative Repeat Count
    if (count < 0) return {};

    // Perform the repetition
    std::string result;
    if (count > 0 && !strLeft.empty()) {
        result.reserve(strLeft.size() * count);
    }

    for (int i = 0; i < count; ++i) {
        result += strLeft;
    }

    return Value(result);
}

Value Value::SEQ(const Value& oper) const {
    if (IsErr() || oper.IsErr()) {
        return {}; // Already correct
    }

    std::string left, right;

    // Convert left operand (*this)
    if (IsString()) {
        left = GetString();
    } else if (IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << GetNum();
        left = ss.str();
    } else {
        return {};
    }

    // Convert right operand (op)
    if (oper.IsString()) {
        right = oper.GetString();
    } else if (oper.IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << oper.GetNum();
        right = ss.str();
    } else {
        return {};
    }

    return Value(left == right);
}

Value Value::operator+(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    return {left + right};
}

Value Value::operator-(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    return {left - right};
}

Value Value::operator/(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    return {left / right};
}

Value Value::operator%(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {}; // Already correct
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }
    int l = static_cast<int>(left);
    int r = static_cast<int>(right);
    double result = l % r;
    return {result};
}

Value Value::operator==(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    return {left == right};
}

Value Value::operator>=(const Value& op) const {
    double left, right;
    if (IsErr() || op.IsErr()) {
        return {};
    }
    //Left Operand
    if (IsNum()) {
        left = GetNum();
    }
    else if (IsString()) {
        try {
            left = stod(GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    //Right Operand
    if (op.IsNum()) {
        right = op.GetNum();
    }
    else if (op.IsString()) {
        try {
            right = stod(op.GetString());
        }
        catch (...) {
            return {};    
        }
    }
    else {
        return {};    
    }

    return {left >= right};
}

Value Value::Expon(const Value& oper) const {
    if (IsErr() || oper.IsErr()) {
        return {};
    }
    if (!oper.IsNum() || !IsNum()) {
        return {};
    }
    double left = GetNum();
    double right = oper.GetNum();
    return {pow(left, right)};
}

Value Value::SGT(const Value& oper) const {
    if (IsErr() || oper.IsErr()) {
        return {};
    }

    std::string left, right;

    if (IsString()) {
        left = GetString();
    } else if (IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << GetNum();
        left = ss.str();
    } else {
        return {};
    }

    if (oper.IsString()) {
        right = oper.GetString();
    } else if (oper.IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << oper.GetNum();
        right = ss.str();
    } else {
        return {};
    }

    return {left > right};
}

Value Value::SLE(const Value& oper) const {
    if (IsErr() || oper.IsErr()) {
        return {};
    }

    std::string left, right;

    if (IsString()) {
        left = GetString();
    } else if (IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << GetNum();
        left = ss.str();
    } else {
        return {};
    }

    if (oper.IsString()) {
        right = oper.GetString();
    } else if (oper.IsNum()) {
        std::ostringstream ss;
        ss << std::noshowpoint << oper.GetNum();
        right = ss.str();
    } else {
        return {};
    }

    return {left <= right};
}

Value Value::operator&&(const Value& op) const {
    if (IsErr() || op.IsErr()) {
        return {};
    }
    bool left = true;
    bool right = true;
    if (GetNum() == 0 || GetString().empty()) {
        left = false;
    }
    else if (GetBool()) {
        left = GetBool();
    }
    if (op.GetNum() == 0 || op.GetString().empty()) {
        right = false;
    }
    else if (op.GetBool()) {
        right = op.GetBool();
    }
    return {left && right};
}

Value Value::operator||(const Value& op) const {
    if (IsErr() || op.IsErr()) {
        return {};
    }
    bool left = true;
    bool right = true;
    if (GetNum() == 0) {
        left = false;
    }
    else if (GetString().empty()) {
        left = false;
    }
    else if (GetBool()) {
        left = GetBool();
    }
    if (op.GetNum() == 0) {
        right = false;
    }
    else if (op.GetString().empty()) {
        right = false;
    }
    else if (op.GetBool()) {
        right = op.GetBool();
    }
    return {left || right};
}

Value Value::operator!() const {
    if (IsErr()) { //
        return {};
    }
    bool left = true;
    if (GetNum() == 0) {
        left = false;
    }
    else if (GetString().empty()) {
        left = false;
    }
    else if (GetBool()) {
        left = GetBool();
    }
    return {!left};
}