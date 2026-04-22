// Implementation for Problem 112 - shell 模拟
// Only allowed headers per template
#include <string>
#include <cstring>
#include <vector>
#include <map>
#include <functional>
// WARNING: NO more headers allowed!

using std::pair;
using std::string;
using std::vector;
using std::map;
using std::function;

namespace final {
    class arguments {
    private:
        // WARNING: You cannot add more member variables.
        int _argc;
        char** _argv;

        static char* dup_cstr(const string& s) {
            char* p = new char[s.size() + 1];
            std::memcpy(p, s.c_str(), s.size() + 1);
            return p;
        }

        static char** alloc_argv(int n) {
            return n > 0 ? new char*[n] : nullptr;
        }

        static void free_argv(int n, char** arr) {
            if (!arr) return;
            for (int i = 0; i < n; ++i) delete[] arr[i];
            delete[] arr;
        }

    public:
        arguments() : _argc(0), _argv(nullptr) {}

        explicit arguments(const string& cmd) : _argc(0), _argv(nullptr) {
            vector<string> tokens;
            string cur;
            for (size_t i = 0; i < cmd.size(); ++i) {
                char c = cmd[i];
                if (c == ' ') {
                    if (!cur.empty()) { tokens.push_back(cur); cur.clear(); }
                } else {
                    cur.push_back(c);
                }
            }
            if (!cur.empty()) tokens.push_back(cur);

            _argc = static_cast<int>(tokens.size());
            if (_argc == 0) { _argv = nullptr; return; }

            _argv = alloc_argv(_argc);
            for (int i = 0; i < _argc; ++i) _argv[i] = dup_cstr(tokens[i]);
        }

        // Rule of five to manage ownership safely
        arguments(const arguments& other) : _argc(other._argc), _argv(nullptr) {
            if (_argc > 0) {
                _argv = alloc_argv(_argc);
                for (int i = 0; i < _argc; ++i) _argv[i] = dup_cstr(other._argv[i]);
            }
        }

        arguments& operator=(const arguments& other) {
            if (this == &other) return *this;
            free_argv(_argc, _argv);
            _argc = other._argc;
            _argv = nullptr;
            if (_argc > 0) {
                _argv = alloc_argv(_argc);
                for (int i = 0; i < _argc; ++i) _argv[i] = dup_cstr(other._argv[i]);
            }
            return *this;
        }

        arguments(arguments&& other) noexcept : _argc(other._argc), _argv(other._argv) {
            other._argc = 0;
            other._argv = nullptr;
        }

        arguments& operator=(arguments&& other) noexcept {
            if (this == &other) return *this;
            free_argv(_argc, _argv);
            _argc = other._argc;
            _argv = other._argv;
            other._argc = 0;
            other._argv = nullptr;
            return *this;
        }

        ~arguments() {
            free_argv(_argc, _argv);
            _argv = nullptr;
            _argc = 0;
        }

        // WARNING: You cannot modify the following functions
        int argc() const { return _argc; }
        char** argv() const { return _argv; }
    };

    // You don't need to modify shell.
    class shell {
    private:
        map<int, arguments> running_list;
    public:
        shell() = default;

        void run(int pid, const string& cmd, const function<void(int, char**)>& invoked) {
            running_list.emplace(pid, cmd);
            invoked(running_list[pid].argc(), running_list[pid].argv());
        }

        int subprocessExit(int pid, int return_value) {
            running_list.erase(pid);
            return return_value;
        }
        vector<int> getRunningList() const {
            vector<int> rt;
            for (auto& pair:running_list)rt.push_back(pair.first);
            return rt;
        }
    };
}
