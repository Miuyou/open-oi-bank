#include <bits/stdc++.h>
using namespace std;
string buf[200005];
bool closed[200005];

void send(int i)
{
    cout << buf[i];
    buf[i].clear();
}
int main()
{
    int m, q;
    cin >> m >> q;
    bool any = false;
    while (q--)
    {
        char c;
        int i;
        cin >> c >> i;
        if (c == 'W')
        {
            string s;
            cin >> s;
            if (!closed[i])
            {
                buf[i] += s;
                any = true;
            }
        }
        else if (!closed[i])
        {
            send(i);
            if (c == 'C')
                closed[i] = true;
        }
    }
    for (int i = 1; i <= m; ++i)
        if (!closed[i])
            send(i);
    if (!any)
        cout << "EMPTY";
}
