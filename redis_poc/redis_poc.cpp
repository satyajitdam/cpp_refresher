#include <iostream>
#include <hiredis/hiredis.h>
#include <string>
#include <map>
#include <cstring>

using namespace std;

class RedisWriter {
    private:
        redisContext *c = nullptr;

    public:
        RedisWriter(const string& host, const int& port) {
            c = redisConnect(host.c_str(), port);
            if (c == NULL || c->err) {
                std::cerr << "Connection error: " << (c ? c->errstr : "out of memory") << std::endl;
            }
        }

        bool isConnected() const { return c != nullptr && c->err == 0; }

        bool write(const string& key, const string& value) {
            if (!isConnected()) return false;
            redisReply *r = (redisReply *)redisCommand(c, "SET %s %s", key.c_str(), value.c_str());
            bool success = r && r->type == REDIS_REPLY_STATUS && strcmp(r->str, "OK") == 0;
            if (r) freeReplyObject(r);
            return success;
        }

        bool read(const string& key, string& value) {
            if (!isConnected()) return false;
            redisReply *r = (redisReply *)redisCommand(c, "GET %s", key.c_str());
            bool success = r && r->type == REDIS_REPLY_STRING;
            if (success) value = r->str;
            if (r) freeReplyObject(r);
            return success;
        }

        bool writeHash(const string& key, const map<string, string>& hash) {
            if (!isConnected()) return false;
            redisReply *r = nullptr;
            for (const auto& [field, value] : hash) {
                r = (redisReply *)redisCommand(c, "HSET %s %s %s", key.c_str(), field.c_str(), value.c_str());
                if (!r || r->type == REDIS_REPLY_ERROR) {
                    if (r) freeReplyObject(r);
                    return false;
                }
                if (r) freeReplyObject(r);
            }
            return true;
        }

        bool readHash(const string& key, map<string, string>& hash) {
            if (!isConnected()) return false;
            redisReply *r = (redisReply *)redisCommand(c, "HGETALL %s", key.c_str());
            if (!r || r->type != REDIS_REPLY_ARRAY) {
                if (r) freeReplyObject(r);
                return false;
            }
            for (size_t i = 0; i < r->elements; i += 2) {
                hash[r->element[i]->str] = r->element[i + 1]->str;
            }
            if (r) freeReplyObject(r);
            return true;
        }

        ~RedisWriter() {
            if (c) redisFree(c);
        }

};

int main(void) {
    RedisWriter rw("127.0.0.1", 6379);
    if (!rw.isConnected()) {
        cerr << "Connection error" << endl;
        return 1;
    }

    map<string, string> data{
        {"poc:key:1", "{\"value\":\"one\"}"},
        {"poc:key:2", "{\"value\":\"two\"}"},
        {"poc:key:3", "{\"value\":\"three\"}"},
        {"poc:key:4", "{\"value\":\"four\"}"},
        {"poc:key:5", "{\"value\":\"five\"}"}
    };

    for (const auto& [key, value] : data) {
        bool success = rw.write(key, value);
        cout << "SET " << key << " -> " << (success ? "OK" : "FAIL") << endl;
    }

    cout << "Done writing data to redis" << endl;

    for (const auto& [key, _] : data) {
        string readValue;
        bool success = rw.read(key, readValue);
        cout << "GET " << key << " -> " << (success ? readValue : "FAIL") << endl;
    }

    cout << "Done reading data from redis" << endl;

    map<string, map<string, string>> hashData{
        {"John", {{"age", "30"}, {"city", "New York"}}},
        {"Alice", {{"age", "25"}, {"city", "Los Angeles"}}},
        {"Bob", {{"age", "40"}, {"city", "Chicago"}}}
    };

    for (const auto& [key, hash] : hashData) {
        bool success = rw.writeHash(key, hash);
        cout << "HSET " << key << " -> " << (success ? "OK" : "FAIL") << endl;
    }

    for (const auto& [key, _] : hashData) {
        map<string, string> readHash;
        bool success = rw.readHash(key, readHash);
        cout << "HGETALL " << key << " -> " << (success ? "OK" : "FAIL") << endl;
        if (success) {
            for (const auto& [field, value] : readHash) {
                cout << "  " << field << ": " << value << endl;
            }
        }
    }

    return 0;
}
