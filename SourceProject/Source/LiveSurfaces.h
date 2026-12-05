#pragma once
#include <array>
#include <mutex>
#include <cstdint>
#include <chrono>
namespace livepresentation {
// The lock covers a complete presentation and native-window destruction. Render
// code never calls the message thread while holding it.
class Surfaces {
public:
 struct Slot{uintptr_t window=0;bool enabled=false,ready=false;double retry=0;};
 struct Result{int active=0,presented=0;};
private:
 std::mutex mutex;std::array<Slot,2>slots{};
public:
 void attach(int role,uintptr_t window){std::lock_guard<std::mutex>lock(mutex);slots[size_t(role)]={window,false,false};}
 void enable(int role,uintptr_t window,bool on){std::lock_guard<std::mutex>lock(mutex);auto&s=slots[size_t(role)];if(s.window==window){if(s.enabled!=on)s.retry=0;s.enabled=on;if(!on)s.ready=false;}}
 bool ready(int role,uintptr_t window){std::lock_guard<std::mutex>lock(mutex);auto&s=slots[size_t(role)];return s.window==window&&s.enabled&&s.ready;}
 template<class Destroy>void detach(int role,uintptr_t window,Destroy destroy){std::lock_guard<std::mutex>lock(mutex);if(slots[size_t(role)].window==window)slots[size_t(role)]={};destroy();}
 void invalidate(){std::lock_guard<std::mutex>lock(mutex);for(auto&s:slots)s.ready=false;}
 template<class Present>Result present(Present fn){std::lock_guard<std::mutex>lock(mutex);Result r;for(int i=0;i<2;++i){auto&s=slots[size_t(i)];if(!s.window||!s.enabled){s.ready=false;continue;}++r.active;double now=std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();if(now>=s.retry){s.ready=fn(i,s.window);s.retry=s.ready?0:now+1.;}r.presented+=s.ready;}return r;}
};
}
