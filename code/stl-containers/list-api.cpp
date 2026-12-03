// p 指向待办链表中的任务。搬走的是原结点，p 仍指向它。
void finish(list<int>& todo, list<int>& done, list<int>::iterator p) {
    done.splice(done.end(), todo, p);
}
