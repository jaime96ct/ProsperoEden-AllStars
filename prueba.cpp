#include "allstars_switch.h"
#include <cassert>
#include <functional>
#include <condition_variable>
#include <memory>
#include <thread>
#include <iostream>
struct CoreMock {
    AllStars::Channel data;
    auto& GetUserChannel(){return data;}
    std::function<void(std::size_t)> cb;
    void RegisterExecuteProgramCallback(std::function<void(std::size_t)>&& f){cb=std::move(f);}
};
struct Session {
    std::mutex mutex;
    std::condition_variable wake;
    bool return_to_menu=false, exited=false, requested=false;
    AllStars::Route target;
};
struct Params {
    enum class Launch {FrontendInitiated, ApplicationInitiated};
    Launch launch_type{};
    int program_index=0, previous_program_index=-1;
};
int main(){
    for(int i=1;i<=3;i++){
        AllStars::Route r;
        for(int next:{i,0}){
            CoreMock system;
            auto p=std::make_shared<Session>();
            AllStars::install(system,p,r);
            system.data={{1,2,3},{4,5}};
            std::thread worker([&]{system.cb(next);system.cb(2);});
            std::unique_lock lock(p->mutex);
            assert(p->wake.wait_for(lock,std::chrono::seconds(2),[&]{return p->requested;}));
            lock.unlock();worker.join();
            Params params;
            CoreMock fresh;
            p->target.prepare(params,fresh);
            assert(params.launch_type==Params::Launch::ApplicationInitiated);
            assert(params.program_index==next && params.previous_program_index==r.index);
            assert(fresh.data==system.data && p->target.hops==r.hops+1);
            r=p->target;
        }
    }
    AllStars::Route r;
    assert(!r.accepts(4) && !r.accepts(0));
    r.hops=16;assert(!r.accepts(3));
    CoreMock system;
    auto p=std::make_shared<Session>();
    p->return_to_menu=true;
    AllStars::install(system,p,{});
    system.cb(3);assert(!p->requested);
    std::cout<<"OK: 0->1/2/3->0, channel, duplicate, limits, exit\n";
}
