#pragma once
#include "Arduino.h"
#include <map>
class Preferences{public:std::map<std::string,std::vector<uint8_t>> data;bool begin(const char*,bool){return true;}
size_t putBytes(const char*k,const void*p,size_t n){data[k]=std::vector<uint8_t>((const uint8_t*)p,(const uint8_t*)p+n);return n;}
size_t getBytesLength(const char*k){return data[k].size();}size_t getBytes(const char*k,void*p,size_t n){auto&i=data[k];n=std::min(n,i.size());memcpy(p,i.data(),n);return n;}
size_t putUChar(const char*k,uint8_t v){return putBytes(k,&v,1);}uint8_t getUChar(const char*k,uint8_t d){uint8_t v=d;if(getBytesLength(k)==1)getBytes(k,&v,1);return v;}
size_t putBool(const char*k,bool v){return putUChar(k,v);}bool getBool(const char*k,bool d){return getUChar(k,d);}
size_t putUShort(const char*k,uint16_t v){return putBytes(k,&v,2);}uint16_t getUShort(const char*k,uint16_t d){uint16_t v=d;if(getBytesLength(k)==2)getBytes(k,&v,2);return v;}};
