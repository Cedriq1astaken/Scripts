#include "val.h"
#include <iostream>
#include <string>

using namespace std;

Value Value::operator*(const Value& op) const{
  	double val1, val2;

    if (this->IsNum()) {
        val1 = this->GetNum();
    }
    else if(this->IsString())  {
        try {
            val1 = stod(this->GetString());
        } catch(invalid_argument& e){
            return Value();
        }
    }
    else{
        return Value();
    }

    if (op.IsNum()) {
        val2 = op.GetNum();
    }
    else if(op.IsString()) {
        try {
            val2 = stod(op.GetString());
        } catch(invalid_argument& e){
            return Value();
        }
    }
    else{
        return Value();
    }

   return Value(val1 * val2);
}

Value Value::operator<(const Value& op) const{
    double val1, val2;

    if (this->IsNum()) {
        val1 = this->GetNum();
    }
    else if(this->IsString())  {
        try {
            val1 = stod(this->GetString());
        } catch(invalid_argument& e){
            return Value();
        }
    }
    else{
        return Value();
    }

    if (op.IsNum()) {
        val2 = op.GetNum();
    }
    else if(op.IsString()) {
        try {
            val2 = stod(op.GetString());
        } catch(invalid_argument& e){
            return Value();
        }
    }
    else{
        return Value();
    }

    return Value(val1 < val2);


}

Value Value::Catenate(const Value& oper) const{
     if (this->IsNum()){
          if (oper.IsNum()) {
              std::ostringstream oss;
              oss << this->GetNum() << oper.GetNum();
              return Value(oss.str());
          }
          if (oper.IsString()) {
              std::ostringstream oss;
              oss << this->GetNum() << oper.GetString();
              return Value(oss.str());
          }
     }
     if (this->IsString()){
          if (oper.IsNum()) {
              std::ostringstream oss;
              oss << this->GetString() << oper.GetNum();
              return Value(oss.str());
          }
          if (oper.IsString()) {
              std::ostringstream oss;
              oss << this->GetString() << oper.GetString();
              return Value(oss.str());
          }
     }
     return Value();
}

Value Value::Repeat(const Value& oper) const{
     if (oper.IsNum()){
         std::ostringstream oss;
         if (this->IsNum()){
             for(int i = 0; i < (int) oper.GetNum(); i++){
                 oss << this->GetNum();
             }
         }
         else if (this->IsString()){
             for(int i = 0; i <  (int) oper.GetNum(); i++){
                 oss << this->GetString();
             }
         }
         else return Value();
         return Value(oss.str());
     }
     else if (oper.IsString()){
         std::ostringstream oss;
         int limit;
         try {
             limit = stoi(oper.GetString());
         } catch(invalid_argument& e){
             return Value();
         }

         if (this->IsNum()){
             for(int i = 0; i < limit; i++){
                 oss << this->GetNum();
             }
         }
         else if (this->IsString()){
             for(int i = 0; i < limit; i++){
                 oss << this->GetString();
             }
         }
         else return Value();
         return Value(oss.str());
     }
     else
     return Value();
}

Value Value::SEQ(const Value& oper) const{
    string s1, s2;
    if (this->IsString()) s1 = this->GetString();
    else if (this->IsNum()) s1 = to_string(this->GetNum());
    else return Value();

    if (oper.IsString()) s2 = oper.GetString();
    else if (oper.IsNum()) s2 = to_string(oper.GetNum());
    else return Value();

    return Value(s1 == s2);
}

