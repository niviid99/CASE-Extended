# CASE-Extended
### fork of [original CASE](https://github.com/Hlock-creator/CASE) which makes it better

## PRINT
```
print "text"
```

## VARIABLES
```
set variable = *integer/text*
```

## GET INPUT FROM STDIN
```
ent variable 
```

## IF ELSE
```
if *condition*
*something*
else *condition*
*something*
endif
```

## MATH
```
math variable = *number/variable* -+/* *number/variable*
```

## OOP
```
Class *name* {
  set variable = *text/number*
}
new *name* *object name*
```

## EXAMPLE:
```
Class Player{
  set healt = 100
  set damage = 20
}
new Player hero
new Player enemy
math enemy.healt = enemy.healt - player.damage
print enemy.healt 
```

## WHILE
```
while *condition* {
  *something*
}
```

## EXAMPLE:
```
set a = 20

while a = 20 {
  print "Hello world"
}
```


## WORK WITH FILES
```
write "filename" *text*
read "filename" *variable*  
delete "filename"  
```

## DYNAMIC LIBRARIES
```
libx_load liblibrary.so
libx_call testfunction testArgument
```

## HOW TO CREATE DYNAMIC LIBRARIES
`С` example
```C
extern void print(const unsigned char *arg, size_t size) { 
  printf("%s\n", (const char *)arg);
}
```
`C++` example
```C++
extern "C" void print(const unsigned char *arg, size_t size) { 
  printf("%s\n", (const char *)arg);
}
```
`Rust` example
```Rust
#[unsafe(no_mangle)]
pub extern "C" fn print(arg: *const u8, size: usize) { 
  // *To &str from pointer and println!()*
}
```
