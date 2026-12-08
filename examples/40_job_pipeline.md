# 40 Job Pipeline

This example is the baseline of the job broker: a job farm on PUSH and PULL in one process. A ventilator pushes jobs to worker threads, optionally through a PULL to PUSH streamer, the workers push their results to a sink, and the sink ends the run with a kill signal. The program prints the makespan, the time from the first job to the last result, and the jobs of every worker, so you can see what blind round robin does with skewed jobs and a slow worker.

<!-- NETCOM_STUB: the steps below are written with the example in lecture L072 -->

## What you will learn

- How PUSH deals jobs in turn to its peers without knowing whether a worker is busy, and why a slow worker then holds jobs that idle workers could run.
- How skewed job durations stretch the makespan of a round-robin farm.
- Why a PUSH socket blocks at its high-water mark where a PUB socket would drop.
- What the baseline lacks: feedback from the workers, failure detection and retries, the reasons for the broker of the case study.

## Before you start

1. Watch lecture L072 "Baseline: a PUSH/PULL job farm, and why blind round-robin fails" (section S16).
2. Install the build tools once: `sudo apt install build-essential cmake ninja-build python3 git`. The steps of README.md, section "Building the project", also cover Windows with MinGW.
3. Open a terminal and go to the source directory of netcom, the directory that holds `CMakeLists.txt`.
4. If you cloned the repository just now, fetch its submodules once: `git submodule update --init --recursive`
5. Configure the build: `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug`
6. Build every program: `cmake --build build`
7. The program of this example is `build/netcom_example_40_job_pipeline`.

To build only this example, run `cmake --build build --target netcom_example_40_job_pipeline`.

## Run it

```
./build/netcom_example_40_job_pipeline --workers 4 --jobs 400 --skew 0.2
./build/netcom_example_40_job_pipeline --workers 4 --jobs 400 --slow-worker
```
