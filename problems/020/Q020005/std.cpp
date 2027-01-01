#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m;
    cin >> m;
    deque<int> a, b;
    while (m--)
    {
        char c;
        cin >> c;
        if (c == 'M')
        {
            if (a.size() > b.size() || a.back() <= b.front())
            {
                cout << a.back() << "\n";
                a.pop_back();
            }
            else
            {
                cout << b.front() << "\n";
                b.pop_front();
            }
        }
        else
        {
            int x;
            cin >> x;
            if (c == 'L')
                a.push_front(x);
            if (c == 'R')
                b.push_back(x);
            if (c == 'Q')
            {
                int t = a.size();
                if (x <= t)
                    cout << a[x - 1] << "\n";
                else
                    cout << b[x - t - 1] << "\n";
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
