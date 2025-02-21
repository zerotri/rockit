#pragma once

#include <cstdint>
#include <functional>
#include <thread>
#include <zero/zero_fiber.h>
#include <queue>
//#include <tracy/Tracy.hpp>
#include <atomic>
#include <variant>
#include <tracy/TracyC.h>

namespace Rockit {
    class Scheduler;

    class Coroutine {
    public:
        enum class Status {
            None,
            Started,
            Suspended,
            Running,
            Ended,
            Cancelling,
            Cancelled,
            Error
        };

        enum class StackSize {
            Tiny = 4 * 1024,
            Small = 16 * 1024,
            Medium = 64 * 1024,
            Large = 512 * 1024,
            Huge = 1024 * 1024,
        };

        using Context = void *;
        using UserData = void *;
        using Entrypoint = std::function<UserData(Coroutine &coroutine, Coroutine::UserData userData)>;

    protected:
        Coroutine *caller = nullptr;
        const char *description = nullptr;
        Context context = nullptr;
        UserData data = nullptr;
        Entrypoint entrypoint = nullptr;
        Status status = Status::None;
        std::size_t stackSize = (size_t) StackSize::Tiny;
        Scheduler *scheduler = nullptr;
        TracyCZoneCtx zone;

    public:
        static UserData EnterIntoCoroutine();

        static UserData ExitFromCoroutine();

        static Coroutine *GetCurrentlyActiveCoroutine();

        static Context GetCurrentlyActiveContext();

    public:
        Coroutine() = default;

        explicit Coroutine(Context context, const char *description = nullptr);

        Coroutine(StackSize stackSize, Entrypoint entrypoint, const char *description = nullptr);

        ~Coroutine();

        [[nodiscard]] bool IsActive() const;

        [[nodiscard]] bool IsRunning() const;

        UserData Resume(Scheduler* scheduler, UserData data);

        UserData Yield(Coroutine::UserData data);

        UserData Cancel();

        UserData SwapToContext();

        UserData GetUserData() { return data; };

        void SetUserData(UserData newData) { data = newData; };

        Status GetStatus() { return status; };

        void SetStatus(Status newStatus) { status = newStatus; };

        Coroutine *GetCaller() const { return caller; };

        void SetCaller(Coroutine *newCaller) { caller = newCaller; };

        Context GetContext() const { return context; };

        void SetContext(Context newContext) { context = newContext; };

        Scheduler *GetScheduler() const { return scheduler; };

        void SetScheduler(Scheduler *newScheduler) { scheduler = newScheduler; };

        const char *GetDescription() const { return description; }

        Entrypoint GetEntrypoint();
    };

    Coroutine::UserData Resume(Coroutine *coroutine, Coroutine::UserData data);

    Coroutine::UserData Yield(Coroutine::UserData data);

    constexpr int NumThreads = 4;


#ifndef ZERO_JOBS_TIMING_ERROR
#define ZERO_JOBS_TIMING_ERROR (0.000001)
#endif

    class SchedulerProfiler {
    private:
        struct TracePoint {
            uint64_t coroutineIdentifier;
            double startTime;
            double endTime;
        };
        std::vector<const char*> descriptions;
        std::vector<TracePoint> traces;
    public:
        void Clear();
        void AddPoint(const TracePoint& point);
        const std::vector<TracePoint> GetWindow(double startTime, double endTime);

    };

    class Scheduler {
    private:
        // mpsc_queue queues[NumThreads];
    public:
        static constexpr double TimingError = 0.000001;
        class Job
        {
        public:
            Coroutine *coroutine;
//            struct zero_fiber_t* fiber;
            std::atomic<int> *statusCounter;
        };
        class BlockedJob
        {
        public:
            using Counter = std::atomic<int>*;
            Job *job;
            enum class ConditionType {
                None,
                Wait_Timer,
                Wait_CounterZero,
                Wait_DataZero
            };

            ConditionType conditionType;
            std::variant<double, Counter> conditionData;
        };

        // thread_local?
        static std::queue<Job*> availableJobs;
        // thread_local?
        static std::queue<Job*> yieldedJobs;
        // thread_local?
        static std::queue<BlockedJob> blockedJobs;
        // thread_local?
        static Job *currentJob;
        // thread_local?
        static double latestTime;

        void Create(const char* description, Coroutine::Entrypoint entrypoint, std::atomic<int> *counter);
        static Coroutine::UserData Yield(Coroutine::UserData userData);
        static Coroutine::UserData Wait(double time, Coroutine::UserData userData = nullptr);
        void Run(double time);
    };
};