# Dining Philosophers

Multithread simulation of the Dining Philosophers problem. This implementation follows the arbitrator solution, preventing deadlock by negating circular waiting. A first in, first out queue has also been implemented to prevent starvation.

## Overview

- The philosopher threads alternate between thinking and eating.
- To eat, philosophers must enter a queue and gain permission from the arbitrator, which is only granted if the philosopher is first in queue and both chopsticks are available.
- Once a philosopher has eaten, they leave the queue, put both chopsticks down, and return to thinking.

## Deadlock and Starvation Prevention

- **Arbitrator:** Uses `pthread_mutex_t` to protect the shared resources, `chopsticks_avail` array and FIFO queue, and a `pthread_cond_t` to wait and broadcast changes made to these resources.
- **FIFO Queue:** Implemented with a fixed-size array (`max_size = 5`) and helper functions (`enqueue`, `dequeue`, `peek`).
