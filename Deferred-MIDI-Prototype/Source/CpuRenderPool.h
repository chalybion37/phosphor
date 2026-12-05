#pragma once
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <vector>
#include <exception>
#include <algorithm>
namespace cpurender {
inline thread_local int requested=1;
inline int available(){auto n=std::thread::hardware_concurrency();return std::clamp(int(n?n:2),1,8);}
inline int effective(int choice){return choice>0?std::clamp(choice,1,available()):std::min(4,std::max(1,available()-2));}
struct Scope{int prior;explicit Scope(int workers):prior(requested){requested=effective(workers);}~Scope(){requested=prior;}Scope(const Scope&)=delete;Scope&operator=(const Scope&)=delete;};
// Persistent shared workers. Calls serialize at the job boundary, bounding total
// background threads across multiple plugin instances and offline jobs.
class Pool {
 std::mutex submission,mutex;std::condition_variable start,done;std::vector<std::thread>threads;std::function<void(int,int)>job;std::exception_ptr error;bool stopping=false;unsigned generation=0;int participants=1,remaining=0,total=0;
 void worker(int id){unsigned seen=0;std::unique_lock<std::mutex> lock(mutex);for(;;){start.wait(lock,[&]{return stopping||generation!=seen;});if(stopping)return;seen=generation;if(id>=participants)continue;auto task=job;int first=total*id/participants,last=total*(id+1)/participants;lock.unlock();std::exception_ptr failure;try{task(first,last);}catch(...){failure=std::current_exception();}lock.lock();if(failure&&!error)error=failure;if(--remaining==0)done.notify_one();}}
public:
 Pool(){for(int i=1;i<available();++i)threads.emplace_back([this,i]{worker(i);});}
 ~Pool(){{std::lock_guard<std::mutex>lock(mutex);stopping=true;}start.notify_all();for(auto&t:threads)t.join();}
 void run(int count,int workers,std::function<void(int,int)>task){std::lock_guard<std::mutex> submit(submission);{std::lock_guard<std::mutex>lock(mutex);total=count;participants=std::min(workers,int(threads.size())+1);remaining=participants-1;job=task;error=nullptr;++generation;}start.notify_all();std::exception_ptr ownError;try{task(0,count/participants);}catch(...){ownError=std::current_exception();}std::unique_lock<std::mutex>lock(mutex);done.wait(lock,[&]{return remaining==0;});auto failure=ownError?ownError:error;job={};lock.unlock();if(failure)std::rethrow_exception(failure);}
};
inline Pool& shared(){static Pool pool;return pool;}
template<class Fn>void rows(int count,Fn&& fn){if(requested<=1||count<64){fn(0,count);return;}shared().run(count,requested,std::forward<Fn>(fn));}
}
