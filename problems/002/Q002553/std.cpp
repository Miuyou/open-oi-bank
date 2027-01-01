#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    deque<int> a, b;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'D')
        {
            if (a.empty())
                puts("0");
            else
            {
                printf("%d\n", a.back());
                a.pop_back();
            }
        }
        else
        {
            int x;
            cin >> x;
            if (c == 'L')
                a.push_front(x);
            else if (c == 'R')
                b.push_back(x);
            else
            {
                if (a.size() > b.size())
                {
                    b.push_front(a.back());
                    a.pop_back();
                }
                a.push_back(x);
            }
        }
        if (a.size() > b.size() + 1)
        {
            b.push_front(a.back());
            a.pop_back();
        }
        else if (a.size() < b.size())
        {
            a.push_back(b.front());
            b.pop_front();
        }
    }
}
