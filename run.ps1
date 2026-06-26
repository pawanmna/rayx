ninja -C build
build/raytracer.exe | Out-File -Encoding ascii image.ppm
./image.ppm
