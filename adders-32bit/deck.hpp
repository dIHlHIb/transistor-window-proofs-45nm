#pragma once
#include <iostream>
#include <fstream>
#include <algorithm>
#include <array>
#include <vector>
using namespace std;
inline void require(bool b,const char* msg){if(!b)throw runtime_error(msg);}
struct Range {int l,h;};
