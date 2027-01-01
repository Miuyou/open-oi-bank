#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    deque<int> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        if (q.empty() || x < q.front())
            q.push_front(x);
        else
            q.push_back(x);
    }
    for (int i = 0; i < n; ++i)
        printf("%d%c", q[i], i == n ? '\n' : ' ');
}
