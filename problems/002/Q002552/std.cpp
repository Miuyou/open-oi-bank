#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q, rev = 0;
    cin >> q;
    deque<int> a;
    while (q--)
    {
        char c, s;
        int x;
        cin >> c;
        if (c == 'F')
            rev ^= 1;
        else if (c == 'Q')
        {
            cin >> x;
            int n = a.size();
            if (x > n)
                puts("-1");
            else
                printf("%d\n", a[rev ? n - x : x - 1]);
        }
        else
        {
            cin >> s;
            int d = (s == 'R') ^ rev;
            if (c == 'A')
            {
                cin >> x;
                if (d)
                    a.push_back(x);
                else
                    a.push_front(x);
            }
            else if (!a.empty())
            {
                if (d)
                    a.pop_back();
                else
                    a.pop_front();
            }
        }
    }
}
