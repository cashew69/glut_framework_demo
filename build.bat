cl.exe /c /EHsc /I C:\freeglut\include main.c land.c triangle.c rectangle.c rotate.c
link.exe main.obj land.obj triangle.obj rectangle.obj rotate.obj  /LIBPATH:C:\freeglut\lib\x64 freeglut.lib /SUBSYSTEM:CONSOLE
