#pragma once

#include <dlfcn.h>
#include <fcntl.h>
#include <iostream>
#include <unistd.h>

struct gbm_ctx {
    int fd_card;
    struct gbm_device* gbm_dev{NULL};
    gbm_device* (*gbm_create_device)(int fd){NULL};
    gbm_device* (*gbm_device_destroy)(gbm_device* fd){NULL};
    void* libgbm_h{NULL};
    bool is_ok {true};

    gbm_ctx(const gbm_ctx&) = delete;
    
    inline void fail(const char* msg) {
        is_ok = false;
        std::cerr << msg;
    }

    inline void clear() {
        if (gbm_dev)
            gbm_device_destroy(gbm_dev);

        if (libgbm_h)
            dlclose(libgbm_h);
        
        if (fd_card > 0)
            close(fd_card);
    };

    inline bool err_check() {
        auto err = dlerror();
            
        if (err) {
            fail(err);
            clear();
            return 1;
        }

        return 0;
    }

    inline ~gbm_ctx() {
        clear();
    }

    inline gbm_ctx(const char* libgbm_path, const char* card_dev_path) {
        libgbm_h = dlopen(libgbm_path, RTLD_LAZY);
        if (!libgbm_h) {
            fail("error while opening libgbm");
            clear();
            return;
        }

        dlerror();

        gbm_create_device = reinterpret_cast<gbm_device* (*)(int fd)>(dlsym(libgbm_h, "gbm_create_device"));
        if (err_check()) return;
        gbm_device_destroy = reinterpret_cast<gbm_device* (*)(gbm_device* fd)>(dlsym(libgbm_h, "gbm_device_destroy"));
        if (err_check()) return;
        
        fd_card = open(card_dev_path, O_RDWR | O_CLOEXEC);
        
        if (fd_card < 0) {
            fail("can't open card dev file");
            clear();
            return;
        }

        gbm_dev = gbm_create_device(fd_card);
        
        if (!gbm_dev) {
            fail("can't gbm_create_device");
            clear();
        } else {
            dlerror();
        }
    }
};