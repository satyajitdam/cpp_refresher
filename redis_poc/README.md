#Install Redis and the hiredis development library
sudo apt update
sudo apt install redis-server libhiredis-dev

#Start Redis and verify it is responding
sudo systemctl start redis-server
redis-cli ping
#Expected output: PONG

#Build the project
cmake -S . -B build && cmake --build build

#Run the project
./build/redis_poc

#Clean the project
cmake --build build --target clean