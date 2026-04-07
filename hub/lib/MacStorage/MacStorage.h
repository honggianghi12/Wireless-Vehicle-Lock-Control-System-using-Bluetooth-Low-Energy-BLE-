#ifndef MACSTORAGE_H
#define MACSTORAGE_H

#include <Arduino.h>

class MacStorage {
  public:
    void begin(const char *ns = "macs");
    bool add(const String &mac);
    bool remove(const String &mac);
    bool isWhitelisted(const String &mac);
    void listAll();
    int count();
};

extern MacStorage macStorage;

#endif
