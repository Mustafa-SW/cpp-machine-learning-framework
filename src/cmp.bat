g++ -c *.cpp -I ..\include
ar rcs ..\lib\mlcpp.lib *.o
del *.o