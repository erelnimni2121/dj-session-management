# DJ Session Management System

A C++11 systems-programming project that simulates management of audio-track metadata, playlists, controller caching and mixing operations. It is a simulation, not an audio player or a real audio-processing application.

## Technical features

- Manual memory management and the Rule of Five for owning objects.
- Move-only pointer ownership through a custom pointer wrapper.
- Polymorphic track types and cloning.
- Linked playlist management.
- Least Recently Used (LRU) caching in the controller.
- Separation of library, controller and mixing responsibilities.

## Build and run

Requirements: Linux or WSL, a C++11-compatible compiler (GCC), and Make.

```bash
make
./bin/dj_manager
./bin/dj_manager -I -A
```

The first invocation runs the built-in demonstration/test program. The second runs a simulated session using the included synthetic metadata configuration (`bin/dj_config.txt`).

## Code organization

`include/` and `src/` contain the corresponding class declarations and implementations. `DJSession` coordinates the services, `LRUCache` manages the controller cache, and `SessionFileParser` loads track metadata and playlist configurations.

The sample configuration contains synthetic track metadata. Generated binaries and logs are not included.
