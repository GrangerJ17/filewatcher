#include <iostream>
#include <unistd.h>
#include <cstdint>
#include <sys/inotify.h>
#include <vector>


// Conflate all read events into one struct for processing
class FileEvent {
  private:
    std::vector<std::uint32_t> m_events {};
    std::string_view m_file {};

  public:


    void addEvent(uint32_t e) {
      m_events.push_back(e);
    }

    std::string_view getFile() {
      return m_file;
    }

    FileEvent(std::string_view s) : m_file{s} {}

    FileEvent(const FileEvent& other) = default;

    FileEvent& operator=(const FileEvent& other) = default;


};
        

constexpr int MAX_MSG { 4096 };


int main() {

  int notifyFd { inotify_init1(0) };   // default blocking behavious
  
  std::string testPath { "/home/james/Projects/filewatch/src/test_file.txt" };

  inotify_add_watch(notifyFd, testPath.c_str(), IN_ALL_EVENTS );

  std::vector<std::byte> inBuf (MAX_MSG);

  while(true) {

    struct inotify_event* event {};

    ssize_t bytesRead { read(notifyFd, inBuf.data(), MAX_MSG * sizeof(std::byte)) }; 
    if (bytesRead == -1 && errno != EAGAIN) {
      perror("read");
      exit(EXIT_FAILURE);
    }


     FileEvent newEvent {testPath};

    for( std::byte* ptr = reinterpret_cast<std::byte*>(inBuf.data()) ; ptr < reinterpret_cast<std::byte*>(inBuf.data()) + bytesRead ; ptr += sizeof(*event) + event->len) {
      


      event = reinterpret_cast<struct inotify_event*>( ptr );


      newEvent.addEvent(event->mask);


    }


  }




  
  

}






























