#include <bits/stdc++.h>
using namespace std;
class Frame
{
    static int count;
    int id, art;

public:
    Frame(int v) : id(++count), art(v) {}
    Frame(const Frame &a) : id(++count), art(a.art) {}
    Frame &operator=(const Frame &a)
    {
        art = a.art;
        return *this;
    }
    void print() const
    {
        cout << id << ' ' << art << '\n';
    }
};
int Frame::count = 0;

int main()
{
    int q;
    cin >> q;
    deque<Frame> a;
    vector<Frame *> p(1);
    while (q--)
    {
        char t;
        int i;
        cin >> t >> i;
        if (t == 'N' || t == 'C')
        {
            if (t == 'N')
                a.emplace_back(i);
            else
                a.emplace_back(*p[i]);
            p.push_back(&a.back());
        }
        else
        {
            int j;
            cin >> j;
            if (t == 'S')
                *p[i] = *p[j];
            else
                swap(p[i], p[j]);
        }
    }
    for (int i = 1; i < (int)p.size(); ++i)
        p[i]->print();
}
