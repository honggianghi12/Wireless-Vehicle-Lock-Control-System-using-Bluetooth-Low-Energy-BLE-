#include "MacStorage.h"
#include <Preferences.h>

static Preferences prefs;
static const char *PFX = "mac";
static const char *KEY_COUNT = "count";

void MacStorage::begin(const char *ns) {
  prefs.begin(ns, false);
}

bool MacStorage::add(const String &mac) {
  String m = mac;
  m.toUpperCase();
  // simple normalization
  int c = prefs.getInt(KEY_COUNT, 0);
  // check exists
  for (int i=0;i<c;i++) {
    String key = String(PFX) + String(i);
    String v = prefs.getString(key.c_str(), "");
    if (v == m) return false;
  }
  String key = String(PFX) + String(c);
  prefs.putString(key.c_str(), m);
  prefs.putInt(KEY_COUNT, c+1);
  return true;
}

bool MacStorage::remove(const String &mac) {
  String m = mac; m.toUpperCase();
  int c = prefs.getInt(KEY_COUNT, 0);
  int idx = -1;
  for (int i=0;i<c;i++) {
    String key = String(PFX) + String(i);
    String v = prefs.getString(key.c_str(), "");
    if (v == m) { idx = i; break;}
  }
  if (idx == -1) return false;
  // move last element into idx
  if (c>1 && idx != c-1) {
    String lastKey = String(PFX) + String(c-1);
    String lastVal = prefs.getString(lastKey.c_str(), "");
    String destKey = String(PFX) + String(idx);
    prefs.putString(destKey.c_str(), lastVal);
  }
  // remove last
  String lastKey = String(PFX) + String(c-1);
  prefs.remove(lastKey.c_str());
  prefs.putInt(KEY_COUNT, c-1);
  return true;
}

bool MacStorage::isWhitelisted(const String &mac) {
  String m = mac; m.toUpperCase();
  int c = prefs.getInt(KEY_COUNT, 0);
  for (int i=0;i<c;i++) {
    String key = String(PFX) + String(i);
    String v = prefs.getString(key.c_str(), "");
    if (v == m) return true;
  }
  return false;
}

void MacStorage::listAll() {
  int c = prefs.getInt(KEY_COUNT, 0);
  Serial.printf("Whitelist count: %d\n", c);
  for (int i=0;i<c;i++) {
    String key = String(PFX) + String(i);
    String v = prefs.getString(key.c_str(), "");
    Serial.printf("%d: %s\n", i, v.c_str());
  }
}

int MacStorage::count() {
  return prefs.getInt(KEY_COUNT, 0);
}


