#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
#include<climits>
using namespace std;
class Graph 
{
public:
    int V;
    vector<vector<pair<int,int>>>adj;  
    Graph(int vertices=0) 
    {
        V=vertices;
        adj.resize(V);
    }
    void setVertices(int v) 
    {
        V=v;
        adj.clear();
        adj.resize(V);
    }
    void addEdge(int u,int v,int w,bool undirected=true) 
    {
        adj[u].push_back({v,w});
        if(undirected)
            adj[v].push_back({u,w});
    }
    void BFS(int start) 
    {
        vector<bool> visited(V,false);
        queue<int> q;
        visited[start]=true;
        q.push(start);
        cout<<"BFS: ";
        while(!q.empty()) 
        {
            int node=q.front(); q.pop();
            cout<<node<<" ";
            for (auto &p:adj[node]) 
            {
                int next=p.first;
                if(!visited[next]) 
                {
                    visited[next]=true;
                    q.push(next);
                }
            }
        }
        cout<<endl;
    }
    void DFSUtil(int node,vector<bool> &visited) {
        visited[node]=true;
        cout<<node<<" ";
        for(auto &p:adj[node]) 
        {
            int next=p.first;
            if(!visited[next])
                DFSUtil(next,visited);
        }
    }
    void DFS(int start) 
    {
        vector<bool> visited(V,false);
        cout<<"DFS: ";
        DFSUtil(start,visited);
        cout<<endl;
    }
    struct Edge 
    {
        int u,v,w;
    };
    struct DSU 
    {
        vector<int> parent,rank;
        DSU(int n) 
        {
            parent.resize(n);
            rank.resize(n,0);
            for(int i=0;i<n;i++) parent[i]=i;
        }
        int find(int x) 
        {
            if (parent[x]!=x)
                parent[x]=find(parent[x]);
            return parent[x];
        }
        void unite(int a,int b) 
        {
            a=find(a);
            b=find(b);
            if(rank[a]<rank[b]) parent[a]=b;
            else if(rank[a]>rank[b]) parent[b]=a;
            else 
            {
                parent[b]=a;
                rank[a]++;
            }
        }
    };
    void Kruskal() 
    {
        vector<Edge> edges;
        for (int u=0;u<V;u++) 
        {
            for (auto &p:adj[u]) 
            {
                int v=p.first,w=p.second;
                if(u<v)   
                    edges.push_back({u,v,w});
            }
        }
        sort(edges.begin(),edges.end(),[](auto &a,auto &b)
        {
            return a.w<b.w;
        });
        DSU dsu(V);
        int mst_weight=0;
        cout<<"Kruskal MST:\n";
        for (auto &e:edges) 
        {
            if(dsu.find(e.u)!=dsu.find(e.v)) 
            {
                dsu.unite(e.u,e.v);
                cout<<e.u<<" - "<<e.v <<" ("<<e.w<<")\n";
                mst_weight+=e.w;
            }
        }
        cout<<"Total Weight = "<<mst_weight<<endl;
    }
    void Prim() 
    {
        vector<int> key(V,INT_MAX);
        vector<bool> inMST(V,false);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        key[0]=0;
        pq.push({0,0});
        int mst_weight=0;
        cout<<"Prim MST:\n";
        while(!pq.empty()) 
        {
            int u=pq.top().second;
            pq.pop();
            if(inMST[u]) continue;
            inMST[u]=true;
            mst_weight+=key[u];
            for(auto &p:adj[u]) 
            {
                int v=p.first,w=p.second;
                if(!inMST[v]&&w<key[v]) 
                {
                    key[v]=w;
                    pq.push({key[v],v});
                }
            }
        }
        cout<<"Total Weight = "<<mst_weight<<endl;
    }
    void dijkstra(int start) 
    {
        vector<int>dist(V,INT_MAX);
        dist[start]=0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        pq.push({0,start});
        while(!pq.empty()) 
        {
            int d=pq.top().first;
            int node=pq.top().second;
            pq.pop();
            if (d>dist[node]) continue;
            for (auto &p:adj[node]) 
            {
                int next=p.first,w=p.second;
                if (dist[node]+w<dist[next]) 
                {
                    dist[next]=dist[node]+w;
                    pq.push({dist[next],next});
                }
            }
        }
        cout<<"Dijkstra Distances:\n";
        for(int i=0;i<V;i++)
            cout<<start<<" → "<<i<<" = "<<dist[i]<<endl;
    }
};
int main() 
{
    Graph g;
    int choice,V,u,v,w,start;
    while (true) 
    {
        cout<<"\n========== GRAPH MENU ==========\n";
        cout<<"1. Create graph\n";
        cout<<"2. Add edge\n";
        cout<<"3. BFS\n";
        cout<<"4. DFS\n";
        cout<<"5. Kruskal MST\n";
        cout<<"6. Prim MST\n";
        cout<<"7. Dijkstra\n";
        cout<<"0. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;
        switch (choice) 
        {
        case 1:
            cout<<"Enter number of vertices: ";
            cin>>V;
            g.setVertices(V);
            break;
        case 2:
            cout<<"Enter u v weight: ";
            cin>>u>>v>>w;
            g.addEdge(u,v,w,true);
            break;
        case 3:
            cout<<"Start BFS from: ";
            cin>>start;
            g.BFS(start);
            break;

        case 4:
            cout<<"Start DFS from: ";
            cin>>start;
            g.DFS(start);
            break;
        case 5:
            g.Kruskal();
            break;
        case 6:
            g.Prim();
            break;
        case 7:
            cout<<"Enter start node: ";
            cin>>start;
            g.dijkstra(start);
            break;
        case 0:
            return 0;
        default:
            cout<<"Invalid choice!\n";
        }
    }
    return 0;
}
