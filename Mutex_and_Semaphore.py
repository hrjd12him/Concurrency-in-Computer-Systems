""" 
Mutex 

1.Defination  
  1. A mutex is a Mutual exclusion lock 
  2. Only one thread can own tthe mutex at a time . 
  3. It is used for Protection of shared resources . 
2. Ownership 

    1. Has ownership 
    2. Only the Thread that locked it can unlock it. 

3. Counter Vlaue

    1 Binary - > value is always 0 or 1 

protects Critical sections 
Example: Incrementibg globel variable,writing to file. 
if a thread tries to lock an already locked mutex -> it Blocks. 

4 . Deadlock Possibility 
More prone to deadlock
"""


"""
Semaphore 

1. A semaphore is a signal mechanism. 
2. It can allow one or more threads to access a resourece based on a Counter . 
3. it is used for controlling access to a limited number of resourecs . 

4. No ownership Concept 
5. Any thread can signal(release) the semaphore even if it didn't wait on it 
6. can be binary or counting. 
counting semaphore Counting value can be 0 to N . 

Limited access toa resource. 
Example : 
    Only 5 thread scan access DB - > semaphore(5)
    Producer-consumer Queue        #WHAT Do you mean By this can you Code FOr It 
    Task synchronization           what is Task synchronization 

samephore have Pool of resources so that N no of thread can work on that pool 
if count >0  - > enter .
if count == 0 -> block until someone signals . 
Less deadlock but can cause resource starvation.

"""

