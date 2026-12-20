# Filewatcher

Watches files and restarts/reruns its startup commands if relevant events are detected. Aim is to learn to properly handle system calls properly.




## TO DO:

* Move logic for handling events into separate functions
* Handle dynamic file watching. This entails:
  - Creating a daemon that waits for files to watch with attached commands
  - Creating an internal lookup table of currently watched files
  - Restarting the files if any of the modifications relate to the events that file is interested it
