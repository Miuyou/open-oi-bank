#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, d = 1;
    cin >> n >> m;
    deque<int> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        q.push_back(x);
    }
    while (m--)
    {
        char c;
        cin >> c;
        if (c == 'T')
        {
            d = -d;
            continue;
        }
        bool pop = c == 'P';
        if (pop)
            cin >> c;
        bool left = (c == 'L') == (d == 1);
        if (pop)
        {
            if (left)
            {
                cout << d * q.front() << "\n";
                q.pop_front();
            }
            else
            {
                cout << d * q.back() << "\n";
                q.pop_back();
            }
        }
        else
        {
            int x;
            cin >> x;
            if (left)
                q.push_front(d * x);
            else
                q.push_back(d * x);
        }
    }
}
