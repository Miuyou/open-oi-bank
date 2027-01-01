#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int rt, l[N], r[N];
void read()
{
    cin >> n >> rt;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
}

queue<int> q;
int main()
{
    read();
    q.push(rt);
    bool gap = 0;
    int t = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : {l[x], r[x]})
        {
            if (!y)
            {
                gap = 1;
                continue;
            }
            ++t;
            if (gap)
            {
                cout << t;
                return 0;
            }
            q.push(y);
        }
    }
    puts("0");
}
