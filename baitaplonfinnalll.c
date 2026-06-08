#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define num_device 8
enum id {DEVICE0, DEVICE1, DEVICE2, DEVICE3, GATEWAY1, GATEWAY2, DATABASE, SERVER};

void Init_Network(int arr[num_device][num_device]){
    for(int i = 0; i < num_device; i++){
        for(int j=0; j < num_device; j++){
            arr[i][j] = 0;
        }
    }
}

void Add_Link(int arr[num_device][num_device], enum id root_device, enum id dest_device, int weight){
    arr[root_device][dest_device] = weight;
}

char* enum_mapping(int val){
    switch(val){
        case(0):
            return "DEVICE0 " ;
            
        case(1):
            return "DEVICE1 " ;
            
        case(2):
            return "DEVICE2 " ;
            
        case(3):
             return "DEVICE3 " ;
             
        case(4):
            return "GATEWAY1 " ;
            
        case(5):
            return "GATEWAY2 " ;
            
        case(6):
            return "DATABASE " ;
            
        case(7):
            return "SERVER " ;
            
    }
}

//In ra tất cả những con đường kẻ xâm nhập có thể đi đến một node
void survey_all_route(int arr[num_device][num_device], int visit[num_device], int potential_path[num_device], int index, enum id current,enum id target){
    potential_path[index] = current;
    visit[current] = 1;
    if(current == target){
        int i = 0;
        while(potential_path[i] != -1 && i < num_device){
            if(i != 0){
                printf(" -> ");
            }
            printf("%s",enum_mapping(potential_path[i]));
            i++;
        }
        printf("\n");
        return;
    }
    for(int i = 0; i < num_device; i++){
        if(arr[current][i] != 0 && visit[i] == 0){
            survey_all_route(arr, visit, potential_path, index+1, i, target);
            potential_path[index+1] = -1;    
            visit[i] = 0;
        }
    }
}

int Shortest_path(int path[num_device], int visit[num_device]){
    int min = INT_MAX;
    int min_index = - 1;
    for(int i = 0; i < num_device; i++){
        if(path[i] < min && visit[i] != 1){
            min = path[i];
            min_index = i;
        }
    }
    return min_index;
}

void show_shortest_path(int start, enum id target_cop, enum id target, int mother[num_device]){
    if( start == target){
        printf("%s", enum_mapping(start));
        return;
    }
    show_shortest_path(start, target_cop, mother[target], mother);
    if(target != target_cop){
        printf("%s -> ", enum_mapping(target));
    }
    else{
        printf("%s\n", enum_mapping(target));
    }
}

//tìm đường dễ bị tấn công nhất
void finding_shortest_path(int arr[num_device][num_device], enum id start, enum id target, int mother[num_device]){
    if( target == start ){
        printf( "COLLAPSED NODE" );
        return;
    }
    int visit[num_device] = {0};  
    int path[num_device];
    for(int i = 0; i < num_device; i++){
        path[i] = INT_MAX;
    }
    int starting_point = start;
    path[start] = 0;
    //begin finding shortest path
    while(visit[target] != 1){
        int chosen_index = Shortest_path(path,visit);
        if( chosen_index == -1){
           printf( "NO WAY TO %s\n" ,enum_mapping(target));
           return;
        }
        
        visit[chosen_index] = 1;
        for(int i = 0; i < num_device; i++){
           int adding = 0;
           if(arr[chosen_index][i] != 0 && visit[i] != 1){
                adding = arr[start][i] + path[chosen_index];
                if(path[i] > adding){
                    path[i] = adding;
                    mother[i] = chosen_index;
                }
            }
        }
    }
    show_shortest_path(starting_point, target, target, mother);
}

void reach_with_step(int arr[num_device][num_device], enum id root, int max_step){
    if( max_step > num_device/2 && max_step > 0){
        printf("INVALID STEP");
        return;
    }
    static int visit[num_device] = {0};
    if(max_step == 0){
        printf("%s ",enum_mapping(root));
        visit[root] = 1;
        return;
    }
    else{
        printf("%s ",enum_mapping(root));
        visit[root] = 1;
        for(int i = 0; i < num_device; i++){
            if(arr[root][i] != 0 && visit[i] == 0){
                reach_with_step(arr, i, max_step-1);
            }
        }
    }
}
    


void show_network(int arr[num_device][num_device]){
    printf("\n\n");
    printf("Network Matrix: ");
    printf("\n\n");
    printf("%12s","");
    for(int i = 0; i < num_device; i++){
        printf("%3s","|");
        printf("%9s",enum_mapping(i));
    }
    printf("\n");
    for(int i = 0; i < num_device; i++){
       printf("%10s",enum_mapping(i));
        for(int j = 0; j < num_device; j++){
            printf("%5s","|");
            printf("%6d ", arr[i][j]);
        }
        printf("\n");
    }
}

int main(){
    //Create matrix
    int arr[num_device][num_device];
    int start = 0;
    int target = 0;
    int max_step = 0;
    int visit_for_DFS[num_device] = {0};
    int potential_path[num_device];
    int index = 0;
    int mother[num_device] = {0};
    for(int i = 0; i < num_device; i++){
        potential_path[i] = -1;}
    bool running=false;
    while( !running ){
    printf("Enter the starting nodes: ");
    scanf("%d", &start);
    printf("Enter the target nodes: ");
    scanf("%d",&target);
    printf("Enter the step: ");
    scanf("%d",&max_step);
    running = true;
    if( target < 0 || start < 0){
        printf("INVALID NUMBER\n");
        running = false;
    }
    if( target == start ){
        printf( "COLLAPSED NODE\n" );
        running = false;
    }
    if ( max_step < 0 ){
        printf("INVALID STEP\n");
        running = false;
    }
   
}
   
    Init_Network(arr);
    Add_Link(arr,DEVICE0,DEVICE1,2);
    Add_Link(arr,DEVICE0,DEVICE2,1);
    Add_Link(arr,DEVICE0,DEVICE3,2);
    Add_Link(arr,DEVICE1,GATEWAY1,3);
    Add_Link(arr,DEVICE2,DEVICE1,1);
    Add_Link(arr,DEVICE2,DEVICE3,1);
    Add_Link(arr,DEVICE2,GATEWAY1,3);
    Add_Link(arr,DEVICE2,GATEWAY2,4);
    Add_Link(arr,DEVICE3,GATEWAY2,2);
    Add_Link(arr,GATEWAY1,DATABASE,1);
    Add_Link(arr,GATEWAY2,DATABASE,2);
    Add_Link(arr,DATABASE,SERVER,3);
    show_network(arr);
    for(int i = 0; i < 110; i++){
        printf("_");
    }
    printf("\n\n");

    //DFS
    printf("EVERY PATH THAT %s COULD USE:\n",enum_mapping(start));
    survey_all_route(arr, visit_for_DFS, potential_path, index, start,target);
    for(int i = 0; i < 110; i++){
        printf("_");}
    printf("\n\n");

    //Dijkstra
    finding_shortest_path(arr, start, target, mother);
    for(int i = 0;i < 110; i++){
        printf("_");}
    printf("\n\n");

    //reach
    printf("EVERY NODE THAT CAN BE REACH WITHIN %d STEP\n FROM ",max_step); 
    reach_with_step(arr, start, max_step);
    
}
        