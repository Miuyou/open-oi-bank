#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    queue<int> q;
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        if (a)
            q.push(a);
        long long ans = 0, s = 0;
        while (b && !q.empty())
        {
            int x = min(b, q.front());
            ans += s * x;
            s += x;
            q.front() -= x;
            b -= x;
            if (!q.front())
                q.pop();
        }
        cout << ans << "\n";
    }
}
