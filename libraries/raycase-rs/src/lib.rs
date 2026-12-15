use core::{
    panic::{self, PanicInfo},
    slice,
};
use std::{ffi::CString, io::Write, process::exit};

use raylib_ffi::{
    BeginDrawing, ClearBackground, CloseWindow, EndDrawing, InitWindow, WindowShouldClose,
    colors::BLACK,
};

fn wmp(message: &str) -> ! {
    eprintln!("PANIC: {}", message);
    std::io::stdout().flush().unwrap();
    exit(555);
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_init_window(arg: *const u8, size: u32) {
    let slice = unsafe { slice::from_raw_parts(arg, size as usize) };
    let full_arg = String::from_utf8_lossy(slice).to_string();
    let splited: Vec<&str> = full_arg.split("|").collect();
    if splited.len() != 3 {
        wmp("rl_init_window: WRONG ARGUMENTS");
    }
    let title = CString::new(splited[2]).unwrap();
    unsafe {
        InitWindow(
            splited[0].parse().unwrap(),
            splited[1].parse().unwrap(),
            title.as_ptr(),
        );
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_mainloop(arg: *const u8, size: u32) {
    unsafe {
        while !WindowShouldClose() {
            BeginDrawing();
            ClearBackground(BLACK);
            EndDrawing();
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_close_window(arg: *const u8, size: u32) {
    unsafe {
        CloseWindow();
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn ffitest_panic(arg: *const u8, size: u32) {
    wmp("ffitest_panic: PANIC WITHOUT STACK UNWINDING TEST");
}
