use core::slice;
use std::{io::Write, process::exit};

use raylib_ffi::{
    BeginDrawing, ClearBackground, CloseWindow, EndDrawing, InitWindow, WindowShouldClose,
    colors::BLACK,
};

fn wmp(message: &str) {
    eprintln!("PANIC: {}", message);
    std::io::stdout().flush().unwrap();
    exit(555);
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_init_window(arg: *const u8, size: usize) {
    let slice = unsafe { slice::from_raw_parts(arg, size) };
    let full_arg = String::from_utf8_lossy(slice).to_string();
    let splited: Vec<String> = full_arg.split("|").map(|x| x.to_string()).collect();
    if splited.len() != 3 {
        wmp("rl_init_window: WRONG ARGUMENTS");
    }
    unsafe {
        InitWindow(
            splited[0].parse().unwrap(),
            splited[1].parse().unwrap(),
            splited[2].as_ptr() as *const i8,
        );
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_mainloop(arg: *const u8, size: usize) {
    unsafe {
        while !WindowShouldClose() {
            BeginDrawing();
            ClearBackground(BLACK);
            EndDrawing();
        }
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn rl_close_window(arg: *const u8, size: usize) {
    unsafe {
        CloseWindow();
    }
}
