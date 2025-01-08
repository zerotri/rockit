#include <rockit/core/coroutine.h>
#include <cstdlib>
#include <tracy/Tracy.hpp>


#define ZERO_JOB_DEBUG 0

#define ZERO_FIBER_IMPL
#include <zero/zero_fiber.h>
// Rockit Coroutines
// This coroutine class uses public domain code from Near, available here: https://github.com/creationix/libco

namespace Rockit
{
#if defined(__i386__) || defined(_M_X86)
    #error("Currently not implemented for 32bit x86")
    #define ROCKIT_COROUTINE_X86 (1)
#elif (defined(__amd64__) || defined(_M_AMD64) || defined(_M_X64))
    #define ROCKIT_COROUTINE_X86_64 (1)
#elif defined(__arm__)
    #error("Currently not implemented for arm32")
    #define ROCKIT_COROUTINE_ARM32 (1)
#elif defined(__aarch64__)
//    #error("Currently not implemented for arm64")
    #define ROCKIT_COROUTINE_ARM64 (1)
#elif defined(__EMSCRIPTEN__)
    #error("Currently not implemented for emscripten")
    #define ROCKIT_COROUTINE_EMSCRIPTEN (1)
#endif

#if defined(_WIN32)
    #define ROCKIT_COROUTINE_WINDOWS (1)
    #define ROCKIT_COROUTINE_MPROTECT (1)
#elif defined(__APPLE__)
    #define ROCKIT_COROUTINE_APPLE (1)
#else
    #define ROCKIT_COROUTINE_LINUX (1)
    #define ROCKIT_COROUTINE_MPROTECT (1)
#endif

#if defined(__GNUC__) || defined(__clang__)
    #define ROCKIT_COROUTINE_PRIVATE __attribute__((unused)) static
#else
    #define ROCKIT_COROUTINE_PRIVATE static
#endif

#if defined(_MSC_VER)
    #define thread_local __declspec(thread)
#elif (__STDC_VERSION__ < 201112L || __cplusplus < 201103L) && (defined(__clang__) || defined(__GNUC__))
    #define ROCKIT_COROUTINE_THREAD_LOCAL thread_local
#else
    #if defined(__STDC_VERSION__)
        #define ROCKIT_COROUTINE_THREAD_LOCAL
    #elif defined(__cplusplus)
        #include <threads.h>
        #define ROCKIT_COROUTINE_THREAD_LOCAL thread_local
    #endif
#endif

#if defined(_MSC_VER)
    #define ROCKIT_COROUTINE_SECTION(name) __pragma(code_seg("." #name))
    #define ROCKIT_COROUTINE_THREAD_LOCAL __declspec(thread)
#elif defined(__APPLE__)
    #define ROCKIT_COROUTINE_SECTION(name) __attribute__((section("__TEXT,__" #name)))
//    #define ROCKIT_COROUTINE_THREAD_LOCAL __thread
#else
    #define ROCKIT_COROUTINE_SECTION(name) __attribute__((section("." #name "#")))
#endif

ROCKIT_COROUTINE_PRIVATE void coroutine_return();

// thread_local?
Scheduler::Job *Scheduler::currentJob = nullptr;
// thread_local?
double Scheduler::latestTime = 0.0;
// thread_local?
std::queue<Scheduler::Job*> Scheduler::availableJobs;
// thread_local?
std::queue<Scheduler::Job*> Scheduler::yieldedJobs;
// thread_local?
std::queue<Scheduler::BlockedJob> Scheduler::blockedJobs;

static ROCKIT_COROUTINE_THREAD_LOCAL Coroutine defaultThreadCoroutine;
static ROCKIT_COROUTINE_THREAD_LOCAL Coroutine* currentCoroutine = nullptr;

static ROCKIT_COROUTINE_THREAD_LOCAL uint64_t defaultThreadContext[64] = {0};
static ROCKIT_COROUTINE_THREAD_LOCAL Coroutine::Context activeContext = nullptr;
static void *(*swapContexts)(Coroutine::Context, Coroutine::Context) = nullptr;

#if defined(ROCKIT_COROUTINE_X86_64)


#if defined(ROCKIT_COROUTINE_WINDOWS)

ROCKIT_COROUTINE_SECTION(text);
static const unsigned char coroutineSwapFunction[4096] = {
    0x48, 0x89, 0x22,              /* mov [rdx],rsp          */
    0x48, 0x8b, 0x21,              /* mov rsp,[rcx]          */
    0x58,                          /* pop rax                */
    0x48, 0x89, 0x6a, 0x08,        /* mov [rdx+ 8],rbp       */
    0x48, 0x89, 0x72, 0x10,        /* mov [rdx+16],rsi       */
    0x48, 0x89, 0x7a, 0x18,        /* mov [rdx+24],rdi       */
    0x48, 0x89, 0x5a, 0x20,        /* mov [rdx+32],rbx       */
    0x4c, 0x89, 0x62, 0x28,        /* mov [rdx+40],r12       */
    0x4c, 0x89, 0x6a, 0x30,        /* mov [rdx+48],r13       */
    0x4c, 0x89, 0x72, 0x38,        /* mov [rdx+56],r14       */
    0x4c, 0x89, 0x7a, 0x40,        /* mov [rdx+64],r15       */
  #if !defined(ROCKIT_COROUTINE_NO_SSE)
    0x0f, 0x29, 0x72, 0x50,        /* movaps [rdx+ 80],xmm6  */
    0x0f, 0x29, 0x7a, 0x60,        /* movaps [rdx+ 96],xmm7  */
    0x44, 0x0f, 0x29, 0x42, 0x70,  /* movaps [rdx+112],xmm8  */
    0x48, 0x83, 0xc2, 0x70,        /* add rdx,112            */
    0x44, 0x0f, 0x29, 0x4a, 0x10,  /* movaps [rdx+ 16],xmm9  */
    0x44, 0x0f, 0x29, 0x52, 0x20,  /* movaps [rdx+ 32],xmm10 */
    0x44, 0x0f, 0x29, 0x5a, 0x30,  /* movaps [rdx+ 48],xmm11 */
    0x44, 0x0f, 0x29, 0x62, 0x40,  /* movaps [rdx+ 64],xmm12 */
    0x44, 0x0f, 0x29, 0x6a, 0x50,  /* movaps [rdx+ 80],xmm13 */
    0x44, 0x0f, 0x29, 0x72, 0x60,  /* movaps [rdx+ 96],xmm14 */
    0x44, 0x0f, 0x29, 0x7a, 0x70,  /* movaps [rdx+112],xmm15 */
  #endif
    0x48, 0x8b, 0x69, 0x08,        /* mov rbp,[rcx+ 8]       */
    0x48, 0x8b, 0x71, 0x10,        /* mov rsi,[rcx+16]       */
    0x48, 0x8b, 0x79, 0x18,        /* mov rdi,[rcx+24]       */
    0x48, 0x8b, 0x59, 0x20,        /* mov rbx,[rcx+32]       */
    0x4c, 0x8b, 0x61, 0x28,        /* mov r12,[rcx+40]       */
    0x4c, 0x8b, 0x69, 0x30,        /* mov r13,[rcx+48]       */
    0x4c, 0x8b, 0x71, 0x38,        /* mov r14,[rcx+56]       */
    0x4c, 0x8b, 0x79, 0x40,        /* mov r15,[rcx+64]       */
  #if !defined(ROCKIT_COROUTINE_NO_SSE)
    0x0f, 0x28, 0x71, 0x50,        /* movaps xmm6, [rcx+ 80] */
    0x0f, 0x28, 0x79, 0x60,        /* movaps xmm7, [rcx+ 96] */
    0x44, 0x0f, 0x28, 0x41, 0x70,  /* movaps xmm8, [rcx+112] */
    0x48, 0x83, 0xc1, 0x70,        /* add rcx,112            */
    0x44, 0x0f, 0x28, 0x49, 0x10,  /* movaps xmm9, [rcx+ 16] */
    0x44, 0x0f, 0x28, 0x51, 0x20,  /* movaps xmm10,[rcx+ 32] */
    0x44, 0x0f, 0x28, 0x59, 0x30,  /* movaps xmm11,[rcx+ 48] */
    0x44, 0x0f, 0x28, 0x61, 0x40,  /* movaps xmm12,[rcx+ 64] */
    0x44, 0x0f, 0x28, 0x69, 0x50,  /* movaps xmm13,[rcx+ 80] */
    0x44, 0x0f, 0x28, 0x71, 0x60,  /* movaps xmm14,[rcx+ 96] */
    0x44, 0x0f, 0x28, 0x79, 0x70,  /* movaps xmm15,[rcx+112] */
  #endif
    0xff, 0xe0,                    /* jmp rax                */
};

#include <windows.h>
#undef Yield

static void initCoroutineSwapFunction() {
    #if ROCKIT_COROUTINE_MPROTECT
    DWORD old_privileges;
    VirtualProtect((void*)coroutineSwapFunction, sizeof coroutineSwapFunction, PAGE_EXECUTE_READ, &old_privileges);
    #endif
}
#else

/* ABI: SystemV */
static const unsigned char coroutineSwapFunction[4096] = {
    0x48, 0x89, 0x26,        /* mov [rsi],rsp    */
    0x48, 0x8b, 0x27,        /* mov rsp,[rdi]    */
    0x58,                    /* pop rax          */
    0x48, 0x89, 0x6e, 0x08,  /* mov [rsi+ 8],rbp */
    0x48, 0x89, 0x5e, 0x10,  /* mov [rsi+16],rbx */
    0x4c, 0x89, 0x66, 0x18,  /* mov [rsi+24],r12 */
    0x4c, 0x89, 0x6e, 0x20,  /* mov [rsi+32],r13 */
    0x4c, 0x89, 0x76, 0x28,  /* mov [rsi+40],r14 */
    0x4c, 0x89, 0x7e, 0x30,  /* mov [rsi+48],r15 */
    0x48, 0x8b, 0x6f, 0x08,  /* mov rbp,[rdi+ 8] */
    0x48, 0x8b, 0x5f, 0x10,  /* mov rbx,[rdi+16] */
    0x4c, 0x8b, 0x67, 0x18,  /* mov r12,[rdi+24] */
    0x4c, 0x8b, 0x6f, 0x20,  /* mov r13,[rdi+32] */
    0x4c, 0x8b, 0x77, 0x28,  /* mov r14,[rdi+40] */
    0x4c, 0x8b, 0x7f, 0x30,  /* mov r15,[rdi+48] */
    0xff, 0xe0,              /* jmp rax          */
};

#include <unistd.h>
#include <sys/mman.h>

static void initCoroutineSwapFunction() {
#if ROCKIT_COROUTINE_MPROTECT
    unsigned long long addr = (unsigned long long)coroutineSwapFunction;
    unsigned long long base = addr - (addr % sysconf(_SC_PAGESIZE));
    unsigned long long size = (addr - base) + sizeof coroutineSwapFunction;
    mprotect((void*)base, size, PROT_READ | PROT_EXEC);
#endif
}


Coroutine::Context co_create(unsigned int size, void (*entrypoint)(void), void (*exitpoint)(void),
                     size_t *out_size){
    Coroutine::Context handle;
    if(!swapContexts) {
        initCoroutineSwapFunction();
        swapContexts = (void *(*)(Coroutine::Context, Coroutine::Context))(void*)coroutineSwapFunction;
    }

    if(!activeContext) activeContext = &defaultThreadContext;
    size += 512;  /* allocate additional space for storage */
    size &= ~15;  /* align stack to 16-byte boundary */
    *out_size = size;

    handle = (Coroutine::Context) malloc( (size_t) size);
    if(handle) {
        long long *p = (long long*)((char*)handle + (size_t) size);
        *--p = (long long)exitpoint;     // if entrypoint returns, we want to return to the last one
        *--p = (long long)entrypoint;
        *(long long*)handle = (long long)p;
    }

    return handle;
}
#endif
#elif defined(ROCKIT_COROUTINE_ARM64)
//static thread_local uint64_t co_active_buffer[64]; // defaultThreadContext
//static thread_local Coroutine::Context co_active_handle; // Coroutine::Context activeContext

asm (
        ".text\n"
        ".globl co_switch_aarch64\n"
        ".globl _co_switch_aarch64\n"
        "co_switch_aarch64:\n"
        "_co_switch_aarch64:\n"
        "  stp x8,  x9,  [x1]\n"
        "  stp x10, x11, [x1, #16]\n"
        "  stp x12, x13, [x1, #32]\n"
        "  stp x14, x15, [x1, #48]\n"
        "  str x19, [x1, #72]\n"
        "  stp x20, x21, [x1, #80]\n"
        "  stp x22, x23, [x1, #96]\n"
        "  stp x24, x25, [x1, #112]\n"
        "  stp x26, x27, [x1, #128]\n"
        "  stp x28, x29, [x1, #144]\n"
        "  mov x16, sp\n"
        "  stp x16, x30, [x1, #160]\n"

        "  ldp x8,  x9,  [x0]\n"
        "  ldp x10, x11, [x0, #16]\n"
        "  ldp x12, x13, [x0, #32]\n"
        "  ldp x14, x15, [x0, #48]\n"
        "  ldr x19, [x0, #72]\n"
        "  ldp x20, x21, [x0, #80]\n"
        "  ldp x22, x23, [x0, #96]\n"
        "  ldp x24, x25, [x0, #112]\n"
        "  ldp x26, x27, [x0, #128]\n"
        "  ldp x28, x29, [x0, #144]\n"
        "  ldp x16, x17, [x0, #160]\n"
        "  mov sp, x16\n"
        "  br x17\n"
        ".previous\n"
    );

/* ASM */
extern "C" void *co_switch_aarch64(Coroutine::Context handle, Coroutine::Context current);

static void *(*coroutineSwapFunction)(Coroutine::Context, Coroutine::Context) = nullptr;
static void initCoroutineSwapFunction() {
    coroutineSwapFunction = &co_switch_aarch64;
}

void co_wrap_entrypoint() {
//    ZoneScoped;
    Coroutine *activeCoroutine = Coroutine::GetCurrentlyActiveCoroutine();
    Coroutine::Entrypoint entrypoint = activeCoroutine->GetEntrypoint();
    Coroutine::UserData userData = entrypoint(*activeCoroutine, activeCoroutine->GetUserData());
//    printf("wrapper exiting with data %p\n", userData);
    Coroutine::ExitFromCoroutine();
}

Coroutine::Context co_create(unsigned int size, Coroutine::UserData (*entrypoint)(void), Coroutine::UserData (*exitpoint)(void),
                             size_t *out_size)
{
    size = (size + 1023) & ~1023;
    Coroutine::Context handle = nullptr;
#if HAVE_POSIX_MEMALIGN >= 1
    if (posix_memalign(&handle, 1024, size + 512) < 0)
  return 0;
#else
    handle = memalign(1024, size + 512);
#endif

    if (!handle)
        return handle;

    uint64_t *ptr = (uint64_t*)handle;
    /* Non-volatiles.  */
    ptr[0]  = 0; /* x8  */
    ptr[1]  = 0; /* x9  */
    ptr[2]  = 0; /* x10 */
    ptr[3]  = 0; /* x11 */
    ptr[4]  = 0; /* x12 */
    ptr[5]  = 0; /* x13 */
    ptr[6]  = 0; /* x14 */
    ptr[7]  = 0; /* x15 */
    ptr[8]  = 0; /* padding */
    ptr[9]  = 0; /* x19 */
    ptr[10] = 0; /* x20 */
    ptr[11] = 0; /* x21 */
    ptr[12] = 0; /* x22 */
    ptr[13] = 0; /* x23 */
    ptr[14] = 0; /* x24 */
    ptr[15] = 0; /* x25 */
    ptr[16] = 0; /* x26 */
    ptr[17] = 0; /* x27 */
    ptr[18] = 0; /* x28 */
    ptr[20] = (uintptr_t)ptr + size + 512 - 16; /* x30, stack pointer */
    ptr[19] = ptr[20]; /* x29, frame pointer */
    ptr[21] = (uintptr_t)co_wrap_entrypoint; /* PC (link register x31 gets saved here). */
//    ptr[22] = (uintptr_t)exitpoint; /* PC (link register x31 gets saved here). */

    *out_size = size + 512;
    return handle;
}

Coroutine::Context co_active(void)
{
    if (!activeContext)
        activeContext = defaultThreadContext;
    return activeContext;
}

void co_delete(Coroutine::Context handle)
{
    free(handle);
}

void co_switch(Coroutine::Context handle)
{
    Coroutine::Context co_previous_handle = co_active();
    co_switch_aarch64(activeContext = handle, co_previous_handle);
}
#endif


class CoroutineCancellationException { };

// static methods
Coroutine* Coroutine::GetCurrentlyActiveCoroutine()
{
    if(!currentCoroutine)
    {
        defaultThreadCoroutine = Coroutine(Coroutine::GetCurrentlyActiveContext(), "Scheduler");
        defaultThreadCoroutine.SetStatus(Coroutine::Status::Running);
        currentCoroutine = &defaultThreadCoroutine;
    }

    return currentCoroutine;
}

Coroutine::Context Coroutine::GetCurrentlyActiveContext()
{
    if(!activeContext)
    {
        activeContext = &defaultThreadContext;
    }
    return activeContext;
}

Coroutine::UserData Coroutine::Resume(Scheduler *scheduler, Coroutine::UserData data)
{
    Coroutine *suspendingCoroutine = Coroutine::GetCurrentlyActiveCoroutine();

    if(this->GetStatus() == Coroutine::Status::Ended)
    {
        return nullptr;
    }

    suspendingCoroutine->SetStatus(Coroutine::Status::Suspended);
    this->SetCaller(suspendingCoroutine);
    this->SetUserData(data);
    this->SetScheduler(scheduler);

    Coroutine::Status status = this->GetStatus();
    if(status == Coroutine::Status::Started || status == Coroutine::Status::Suspended)
    {
        this->SetStatus(Coroutine::Status::Running);
    }

    currentCoroutine = this;

    SwapToContext();

    this->SetScheduler(nullptr);
    UserData returnData = this->GetCaller()->GetUserData();
    return returnData;
}

Coroutine::UserData Coroutine::Cancel()
{
    this->SetStatus(Coroutine::Status::Cancelling);
    return this->Resume(this->GetScheduler(), data);
}


Coroutine::UserData Resume(Coroutine* coroutine, Coroutine::UserData data)
{
    return coroutine->Resume(coroutine->GetScheduler(), data);
}

Coroutine::UserData Coroutine::Yield(Coroutine::UserData data)
{
    Coroutine *yieldingCoroutine = Coroutine::GetCurrentlyActiveCoroutine();

    auto status = yieldingCoroutine->GetStatus();
    if( status == Coroutine::Status::Ended || status == Coroutine::Status::Cancelled)
    {
        return nullptr;
    }

    Coroutine *caller = yieldingCoroutine->GetCaller();


    yieldingCoroutine->caller->SetUserData(data);

    status = yieldingCoroutine->GetStatus();
    if( status != Coroutine::Status::Ended && status != Coroutine::Status::Cancelled && status != Coroutine::Status::Cancelling)
    {
        yieldingCoroutine->SetStatus(Status::Suspended);
    }


    caller->SetStatus(Status::Running);

    currentCoroutine = caller;

    caller->SwapToContext();


    if (caller->GetStatus() == Coroutine::Status::Cancelling) {
        throw CoroutineCancellationException();
    }

    UserData returnData = yieldingCoroutine->GetUserData();
    return returnData;
}

Coroutine::UserData Yield(Coroutine::UserData data)
{
    Coroutine *yieldingCoroutine = Coroutine::GetCurrentlyActiveCoroutine();

    return yieldingCoroutine->Yield(data);
}

// non-static methods
Coroutine::Coroutine(Context context, const char* description)
    : description(description)
{
    SetContext(context);
    SetStatus(Status::Started);
}

Coroutine::Coroutine(StackSize stackSize, Entrypoint entrypoint, const char* description)
    : entrypoint(entrypoint), stackSize((((size_t) stackSize) + 512) & ~15), description(description)
{
    Context handle;
    if(!swapContexts) {
        initCoroutineSwapFunction();
        swapContexts = (void *(*)(Context, Context))(void*)coroutineSwapFunction;
    }

    if(!activeContext) activeContext = &defaultThreadContext;

    size_t outSize = 0;
    handle = co_create((int)stackSize, Coroutine::EnterIntoCoroutine, Coroutine::ExitFromCoroutine, &outSize);

    SetStatus(Status::Started);
    SetContext(handle);
}
Coroutine::~Coroutine()
{
    if(context != &defaultThreadContext)
        free(context);
}

bool Coroutine::IsActive() const {
    return (activeContext == this->GetContext());
}
bool Coroutine::IsRunning() const {
    return (status == Status::Running || status == Status::Started || status == Status::Suspended);
}

Coroutine::Entrypoint Coroutine::GetEntrypoint() {
    return entrypoint;
}

Coroutine::UserData Coroutine::SwapToContext() {
    Coroutine::Context previousContext = activeContext;
    activeContext = GetContext();
    auto description = this->GetDescription();
//    TracyFiberEnter(description);
    Coroutine::UserData userData = swapContexts(activeContext, previousContext);
//    TracyFiberLeave;


    return userData;
}

Coroutine::UserData Coroutine::EnterIntoCoroutine() {
    Coroutine* coroutine = Coroutine::GetCurrentlyActiveCoroutine();
    auto userData = coroutine->GetUserData();
    auto description = coroutine->GetDescription();

    try {
        if(coroutine->GetStatus() == Coroutine::Status::Cancelling)
        {
            throw CoroutineCancellationException();
        }
        TracyFiberEnter(description);
//        TracyCZone(ctx, 1);
//        coroutine->zone = ctx;
        auto returnValue = coroutine->entrypoint(*coroutine, userData);
        TracyFiberLeave;
        return returnValue;
    }
    catch (CoroutineCancellationException &e) {
        coroutine->SetStatus(Coroutine::Status::Cancelled);
//        TracyCZoneEnd(coroutine->zone);
        TracyFiberLeave;
        return nullptr;
    }
}
Coroutine::UserData Coroutine::ExitFromCoroutine() {

    Coroutine *coroutine = Coroutine::GetCurrentlyActiveCoroutine();
    Coroutine::UserData returnData = coroutine->GetUserData();
    coroutine->SetStatus(Coroutine::Status::Ended);

    while(coroutine->GetStatus() == Coroutine::Status::Ended) {
        coroutine = coroutine->GetCaller();
    }
    currentCoroutine = coroutine;
    coroutine->SetUserData(returnData);
//    TracyCZoneEnd(coroutine->zone);
    return coroutine->SwapToContext();
}

void Scheduler::Run(double time) {
    Scheduler::latestTime = time;
    std::queue<Scheduler::Job*> runningJobs;

    bool pumpJobQueue = true;

    // TODO(Wynter): The below TODO is no longer true as I've
    // implemented another workaround utilizing a queue of
    // jobs that have yielded during that run. This does limit
    // each job to running only once per run. This may not be
    // an ideal solution in the long run however for the time
    // being we can just continue to call run as many times as
    // we want per frame to counter this issue.
    //
    // TODO(Wynter): If we don't check for time elapsed at
    // the end of this loop, jobs could queue themselves
    // into an endless loop. We could take in a callback
    // that returns true/false for if the job queueing
    // system should exit and run that check at the end
    // of a job burst
    while(pumpJobQueue) {
        int totalJobs = 0;

        int num_jobs = availableJobs.size();
        int num_waiting_jobs = blockedJobs.size();
        totalJobs += num_jobs + num_waiting_jobs;

#if ZERO_JOB_DEBUG == 1
        printf("Running %i/%i jobs after %f\n", num_jobs, num_waiting_jobs, time);
#endif

        while( availableJobs.size() ) {
            runningJobs.push( availableJobs.front() );
            availableJobs.pop();
        }

        int numBlockedJobs = blockedJobs.size();
        for(int i = 0; i < numBlockedJobs; i++) {
            auto blockedJob = std::move(blockedJobs.front());
            blockedJobs.pop();

            bool stillBlocked = false;

            switch(blockedJob.conditionType) {
                case BlockedJob::ConditionType::None:
                    runningJobs.push(blockedJob.job);
                    stillBlocked = false;
                break;
                case BlockedJob::ConditionType::Wait_Timer: {
                    double endTime = std::get<double>(blockedJob.conditionData);
                    if(time >= endTime - TimingError) {
#if ZERO_JOB_DEBUG == 1
                        printf("running job at %f awaiting %f\n", time, endTime);
#endif
                        runningJobs.push(blockedJob.job);
                    }
                    else {
#if ZERO_JOB_DEBUG == 1
                        printf("waiting job at %f until %f\n", time, endTime);
#endif
                        stillBlocked = true;
                    }
                } break;
                case BlockedJob::ConditionType::Wait_CounterZero: {
                    BlockedJob::Counter jobCounter = std::get<BlockedJob::Counter>(blockedJob.conditionData);
                    if(jobCounter->load() == 0) {
                        runningJobs.push(blockedJob.job);
                    }
                    else stillBlocked = true;
                } break;
                case BlockedJob::ConditionType::Wait_DataZero:
                    // TODO(Wynter): Implement wait on zero at address
                    break;
            }
            if(stillBlocked) {
                blockedJobs.push(blockedJob);
            }
        }

        if(!runningJobs.size()) {
            pumpJobQueue = false;
        }
        else {
#if ZERO_JOB_DEBUG == 1
            printf("jobs: t[%i], r[%ld], w[%ld]\n",
                totalJobs,
                runningJobs.size(),
                blockedJobs.size());
#endif
            while( runningJobs.size() ) {
                Job *job = runningJobs.front();
                runningJobs.pop();

                currentJob = job;

#if ZERO_JOB_DEBUG == 1
                printf("Running job at 0x%p\n", job->coroutine);
#endif

                auto &coroutine = *job->coroutine;
                coroutine.Resume(this, nullptr);

                if(coroutine.IsActive() && job->statusCounter) {
                    job->statusCounter->fetch_sub(1);
                }
            }
        }
    }
    while( yieldedJobs.size() ) {
        runningJobs.push(yieldedJobs.front());
        yieldedJobs.pop();
    }
}

void Scheduler::Create(const char* description, Coroutine::Entrypoint entrypoint, std::atomic<int> *counter) {
    Scheduler::Job *job = new Scheduler::Job;
    job->coroutine = new Coroutine(Coroutine::StackSize::Medium, entrypoint, description);

#if ZERO_JOB_DEBUG == 1
    printf("Created job at 0x%p\n", job->coroutine);
#endif

    if(counter) {
        job->statusCounter = counter;
        job->statusCounter->fetch_add(1);
//        ZERO_ATOMIC_INCREMENT(job.status_counter);
    } else {
        job->statusCounter = nullptr;
    }

    availableJobs.push(job);
}

    Coroutine::UserData Scheduler::Yield(Coroutine::UserData userData) {

    Coroutine *currentCoroutine = Coroutine::GetCurrentlyActiveCoroutine();
    Scheduler *currentScheduler = currentCoroutine->GetScheduler();
    if(currentScheduler == nullptr) {
        printf("Calling Scheduler::Yield with null scheduler\n");
    }
#if ZERO_JOB_DEBUG == 1
#endif

    currentScheduler->yieldedJobs.push(currentScheduler->currentJob);
    return currentCoroutine->Yield(userData);
}

Coroutine::UserData Scheduler::Wait(double time, Coroutine::UserData userData) {
#if ZERO_JOB_DEBUG == 1
        printf("Called job_wait: %f\n", time);
#endif

    Coroutine *currentCoroutine = Coroutine::GetCurrentlyActiveCoroutine();
    Scheduler *currentScheduler = currentCoroutine->GetScheduler();
#if ZERO_JOB_DEBUG == 1
    if(currentScheduler == nullptr) {
        printf("Calling Scheduler::Yield with null scheduler\n");
    }
#endif

    Scheduler::Job *currentJob = currentScheduler->currentJob;

    Scheduler::BlockedJob blockedJob = {nullptr};
    blockedJob.job = currentJob;
    blockedJob.conditionType = BlockedJob::ConditionType::Wait_Timer;
    blockedJob.conditionData = latestTime + time;

    currentScheduler->blockedJobs.push(blockedJob);
    return currentCoroutine->Yield(userData);
}

} // namespace Rockit
