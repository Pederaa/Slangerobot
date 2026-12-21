# Snake robot
This repository contains a snake robot simulated in Gazebo Harmonic (ROS 2 Jazzy). The snake uses motors in the joints and the ground friction to propel itself forward. 

The control framework is based on Liljebäck et al. (2012), where the robot follows a curve specified by Bézier-interconnected shape control points. 

Currently, the simulation only works on linux. 

## Requirements
- Linux with and X11 extension. 
- Git (for installation)
- [VSCode](https://code.visualstudio.com/) with the [Dev Containers Extension](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)
- [Docker](https://www.docker.com/)


## Installation
1. Clone the repository:

```
git clone https://github.com/Pederaa/Slangerobot.hit
cd Slangerobot
```

2. Open the folder in VS Code
3. Press 'Ctrl+Shift+P' and run **Dev Containers: Reopen in Container**. This should take 15-20 minutes. 


## Build and run
1. On the **host** machine, you need to allow docker to open windows: 
```
xhost +local:docker
```


2. In a terminal **inside the dev devcontainer**, buidl and source the project: 
```
colcon build --symlink-install
. install/setup.bash
```

3. Then to run the project: 
```
ros2 launch slange snake.launch.py
```

Then you should see two windows pop up. One gazebo-window and one rviz window. 


## Architecture
```mermaid
flowchart TD

    subgraph ROS2 Jazzy
    A[shape_curve manager] -->|Shape control points| B[Joint reference generator]
    A -->|s_head| B 
    end

    B -->|joint_target_angle| ROS_GZ_BRIDGE[ROS-Gz bridge]
    ROS_GZ_BRIDGE -->|/model/slangerobot/joint_target_angle| H[JointTrajectoryController]

    direction LR
    subgraph Gazebo Harmonic

    H --> D[physics]
    
    D-->JointState[JointStatePublisher]
    end
    JointState -->|world/default/model/slangerobot/joint_state| ROS_GZ_BRIDGE
    ROS_GZ_BRIDGE -->|joint_states| A
  
```


## References
Liljebäck, P., Pettersen, K. Y., Stavdahl ,Ø., and Gravdahl J. T. (2012). **A Control Framework for Snake Robot Locomotion based on Shape Control
Points Interconnected by Bézier Curves**
