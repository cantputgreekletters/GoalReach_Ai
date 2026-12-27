from dataclasses import dataclass
import random as rn
from typing import Self
from enum import IntEnum, auto


GRID_SIZE = 20
GRID_LENGTH = 32
OBSTACLE_COUNTER = 32

EPSILON_START : float =  1.0
EPSILON_MIN   : float =  0.05
EPSILON_DECAY : float =  0.995

epsilon : float = EPSILON_START

GAMMA : float = 0.99

AGENT_COUNT : int = 10

NN_LAYER_SIZE = 32

NN_INPUT_SIZE = 8
NN_OUTPUT_SIZE = 4
NN_WEIGHTS_AMOUNT = NN_INPUT_SIZE * NN_LAYER_SIZE + NN_LAYER_SIZE * NN_OUTPUT_SIZE
NN_BIASES_AMOUNT = NN_LAYER_SIZE + NN_OUTPUT_SIZE

NN_LEARNING_RATE = 0.001

class APP_FLAGS(IntEnum):
    SIM_TERMINAL = 0
    LENGTH = auto()

APP_FLAG_ARRAY = [False for _ in range(APP_FLAGS.LENGTH)]

#Output: North, South, East, West

class NeuralNetwork:
    def __init__(self):
        self.weights = [0.0] * NN_WEIGHTS_AMOUNT
        self.biases = [0.0] * NN_BIASES_AMOUNT
        self.hidden = [0.0] * NN_LAYER_SIZE
        self.output = [0.0] * NN_OUTPUT_SIZE

    def Foreward(self, input : tuple[float, ...]) -> None:
        weightIndex = 0

        #Input -> Hidden
        for i in range(NN_LAYER_SIZE):
            sum : float = self.biases[i]

            for j in range(NN_INPUT_SIZE):
                sum += input[j] * self.weights[weightIndex]
                weightIndex += 1

            self.hidden[i] = max((sum, 0.0))

        #Hidden -> Output
        for i in range(NN_OUTPUT_SIZE):
            sum : float = self.biases[NN_LAYER_SIZE + i]

            for j in range(NN_LAYER_SIZE):
                index = NN_INPUT_SIZE * NN_LAYER_SIZE + i * NN_LAYER_SIZE + j

                sum += self.hidden[j] * self.weights[index]

            self.output[i] = sum

    def Backward(self, input : tuple[float, ...], action_idx : int, target : float) -> None:
        outputError : list[float] = [0.0 for _ in range(NN_OUTPUT_SIZE)]
        hiddenError : list[float] = [0.0 for _ in range(NN_LAYER_SIZE)]

        outputError[action_idx] = target - self.output[action_idx]

        for i in range(NN_LAYER_SIZE):
            error : float = 0.0

            for j in range(NN_OUTPUT_SIZE):
                index = NN_INPUT_SIZE * NN_LAYER_SIZE + j * NN_LAYER_SIZE + i
                error += outputError[j] * self.weights[index]

            hiddenError[i] = error * (0.0, 1.0)[self.hidden[i] > 0.0]

        for i in range(NN_OUTPUT_SIZE):
            for j in range(NN_LAYER_SIZE):
                index = NN_INPUT_SIZE * NN_LAYER_SIZE + i * NN_LAYER_SIZE + j

                self.weights[index] += NN_LEARNING_RATE * outputError[i] * self.hidden[j]

            self.biases[NN_LAYER_SIZE + i] += NN_LEARNING_RATE * outputError[i]

        for i in range(NN_LAYER_SIZE):
            for j in range(NN_INPUT_SIZE):
                index = i * NN_INPUT_SIZE + j

                self.weights[index] += NN_LEARNING_RATE * hiddenError[i] * input[j]

            self.biases[i] += NN_LEARNING_RATE * hiddenError[i]

#Static
Online_NN : NeuralNetwork = NeuralNetwork()
Target_NN : NeuralNetwork = NeuralNetwork()

def ranfc() -> float:
    """
    Result in [-1, 1].
    """
    v = rn.random() * 10000
    return v / 5000 - 1.0

class MOVE(IntEnum):
    NONE = 0
    NORTH = auto()
    SOUTH = auto()
    EAST = auto()
    WEST = auto()
    LENGTH = auto()

class GridCoords:
    def __init__(self) -> None:
        self.x : int
        self.y : int

    def distance(self, other : Self) -> float:
        l : float = (self.x - other.x)**2  
        r : float = (self.y - other.y)**2  
        return (l+r)**(0.5)

    def Move(self, move : MOVE) -> bool:
        cond1 = self.x == GRID_LENGTH - 1 and move == MOVE.EAST
        cond2 = self.y == GRID_LENGTH - 1 and move == MOVE.SOUTH
        cond3 = self.x == 0 and move == MOVE.WEST
        cond4 = self.y == 0 and move == MOVE.NORTH
        
        if cond1 or cond2 or cond3 or cond4:
            return False

        movement : GridCoords = GridCoords()
        movement.x = 0
        movement.y = 0

        match move:
            case MOVE.NORTH:
                movement.y = -1
            case MOVE.SOUTH:
                movement.y = 1
            case MOVE.WEST:
                movement.x = -1
            case MOVE.EAST:
                movement.x = 1

        NewAgentPos : GridCoords = GridCoords()

        NewAgentPos.x = self.x + movement.x
        NewAgentPos.y = self.y + movement.y

        if(SIMULATION_MAP[NewAgentPos.y][NewAgentPos.x] == MAP_OBJECT.OBSTACLE):
            return False

        self.x = NewAgentPos.x
        self.y = NewAgentPos.y
        
        return True

    
def fetch_distance(agent_pos : GridCoords, direction : MOVE) -> int:
    dist = GRID_LENGTH
    if direction == MOVE.NORTH or direction == MOVE.SOUTH:
        dir : int = (1, -1)[direction == MOVE.SOUTH]
        next_y = agent_pos.y + dir
        while next_y >= 0 and next_y < GRID_LENGTH:
            if(SIMULATION_MAP[next_y][agent_pos.x] == MAP_OBJECT.OBSTACLE):
                dist = next_y - agent_pos.y
                if(dist < 0): dist = -dist
                break

            next_y += dir
    elif direction == MOVE.EAST or direction == MOVE.WEST:
        dir = (1, -1)[direction == MOVE.EAST]
        next_x = agent_pos.x + dir
        while next_x >= 0 and next_x < GRID_LENGTH:
            if (SIMULATION_MAP[agent_pos.y][next_x] == MAP_OBJECT.OBSTACLE):
                dist = next_x - agent_pos.x
                if(dist < 0): dist = -dist
                break
            next_x += dir

    return dist

AgentStartingPosition : GridCoords = GridCoords()
agents : list[GridCoords] = []

STATE_SIZE : int = 8
class AgentState:
    def __init__(self):
        self.agent_pos = GridCoords()
        self.goal_pos = GridCoords()

        self.obj_dist_north = 0.0
        self.obj_dist_south = 0.0
        self.obj_dist_east = 0.0
        self.obj_dist_west = 0.0



class MAP_OBJECT(IntEnum):
    NULL = 0
    GOAL = auto()
    OBSTACLE = auto()
    LENGTH = auto()


@dataclass
class Experience:
    taken_action: MOVE
    init_state: tuple[float, ...]
    after_state: tuple[float, ...]
    reward: float
    done: bool

RB_BATCH_SIZE : int = 32
RB_TOTAL_EXP : int = 1000

class ReplayBuffer:
    def __init__(self) -> None:
        self.experiences : list[Experience | None] = [None] * RB_TOTAL_EXP
        self.idx : int = 0
        self.size : int = 0

replay_buffer : ReplayBuffer = ReplayBuffer()

SIMULATION_MAP : list[list[MAP_OBJECT]] = [[MAP_OBJECT.NULL]*32 for _ in range(32)]
GoalPos : GridCoords = GridCoords()

def GetAgentState(agent : GridCoords) -> AgentState:
        state = AgentState()
        state.agent_pos.x = agent.x
        state.agent_pos.y = agent.y
    
        state.goal_pos.x = GoalPos.x
        state.goal_pos.y = GoalPos.y

        state.obj_dist_east = float(fetch_distance(agent, MOVE.EAST))
        state.obj_dist_west = float(fetch_distance(agent, MOVE.WEST))
        state.obj_dist_north = float(fetch_distance(agent, MOVE.NORTH))
        state.obj_dist_south = float(fetch_distance(agent, MOVE.SOUTH))

        return state

def ConvertState(state : AgentState) -> tuple[float, ...]:
    fl_GL = float(GRID_LENGTH)
    state_vector : list[float] = [0] * 8
    state_vector[0] = float(state.agent_pos.x / fl_GL)
    state_vector[1] = float(state.agent_pos.y / fl_GL)
    state_vector[2] = float(state.goal_pos.x / fl_GL)
    state_vector[3] = float(state.goal_pos.y / fl_GL)
    state_vector[4] = state.obj_dist_north / fl_GL
    state_vector[5] = state.obj_dist_south / fl_GL
    state_vector[6] = state.obj_dist_east / fl_GL
    state_vector[7] = state.obj_dist_west / fl_GL

    return tuple(state_vector)

def RandomMove() -> MOVE:
    return MOVE(rn.randint(1, MOVE.LENGTH - 1))

def DQN_Predict(state : AgentState) -> MOVE:
    global Online_NN, Target_NN
    state_vector = ConvertState(state)
    Online_NN.Foreward(state_vector)
    max_idx = 0
    for i in range(NN_OUTPUT_SIZE):
        if(Online_NN.output[max_idx] < Online_NN.output[i]):
            max_idx = i

    return MOVE(max_idx + 1) # idx = 0 -> MOVE.NONE

def TrainDQN() -> None:
    if(replay_buffer.size < RB_BATCH_SIZE):
        return

    for i in range(RB_BATCH_SIZE):
        idx = rn.randint(0, replay_buffer.size - 1)

        exp : Experience | None = replay_buffer.experiences[idx]
        if(exp is None):
            print("Something went wrong with fetching experiences from replay buffer")
            continue

        action_idx = exp.taken_action - 1

        target = exp.reward

        if not exp.done:
            Target_NN.Foreward(tuple(exp.after_state))
            max_q = max(Target_NN.output)

            target += GAMMA * max_q

        Online_NN.Foreward(tuple(exp.init_state))

        Online_NN.Backward(tuple(exp.init_state), action_idx, target)


def CalculateReward(previous_state : AgentState, current_state : AgentState):
    R_progress : float
    R_goal : float
    R_obstacle = 0.0
    R_step : float

    
    new_dist : float = current_state.agent_pos.distance(current_state.goal_pos)
    
    R_progress = previous_state.agent_pos.distance(previous_state.goal_pos) - new_dist
    R_progress *= 2.0
    is_done : bool = (current_state.agent_pos.x == current_state.goal_pos.x) and (current_state.agent_pos.y == current_state.goal_pos.y)
    R_goal = 100.0 * is_done
    if(is_done): APP_FLAG_ARRAY[APP_FLAGS.SIM_TERMINAL] = True

    penalty_obstacle = -1.0
    safe_dist = 1.5
    
    dists : tuple[float, ...] = ( #4
        current_state.obj_dist_east,
        current_state.obj_dist_north,
        current_state.obj_dist_south,
        current_state.obj_dist_west
    )
    min_dist = min(dists)
    
    term = safe_dist - min_dist
    if(term > 0):
    
        R_obstacle = penalty_obstacle * term
    
    R_step = -1.0

    return R_progress + R_goal + R_obstacle + R_step

def UpdateEpsilon() -> None:
    global epsilon
    epsilon *= EPSILON_DECAY

    if(epsilon < EPSILON_MIN):
        epsilon = EPSILON_MIN

def UpdateTarget() -> None:

    #Weights
    for i in range(NN_WEIGHTS_AMOUNT):
    
        Target_NN.weights[i] = Online_NN.weights[i];
    
    
    #Biases
    for i in range(NN_BIASES_AMOUNT):
        Target_NN.biases[i] = Online_NN.biases[i];

def SampleTickAgent(agent : GridCoords) -> Experience:
    global epsilon
    current_state : AgentState = GetAgentState(agent)

    action : MOVE

    if(rn.random() < epsilon):
    
        action = RandomMove();
    else:
        action = DQN_Predict(current_state)
    
    
    did_move : bool = agent.Move(action)

    after_action_state : AgentState = GetAgentState(agent)

    #Calculating also checks if the sim is over!
    reward : float = CalculateReward(current_state, after_action_state)
    if(not did_move): reward -= 5.0

    exp : Experience = Experience(        
        init_state = ConvertState(current_state),
        after_state = ConvertState(after_action_state),
        reward = reward,
        taken_action = action,
        done = after_action_state.agent_pos.x == GoalPos.x and GoalPos.y == after_action_state.agent_pos.y
    )

    return exp

def UpdateAgents() -> None:

    for i in range(AGENT_COUNT):
    
        current_agent : GridCoords = agents[i]

        agent_exp : Experience = SampleTickAgent(current_agent);
        AddToRB(agent_exp);
        if(APP_FLAG_ARRAY[APP_FLAGS.SIM_TERMINAL]): return

def InitWeightsEmpty() -> None:

    for i in range(NN_WEIGHTS_AMOUNT):
    
        Online_NN.weights[i] = ranfc() * 0.1
    

    for i in range(NN_BIASES_AMOUNT):
    
        Online_NN.biases[i] = 0.0
    

    UpdateTarget()


def AddToRB(exp : Experience) -> None:
    global replay_buffer
    replay_buffer.experiences[replay_buffer.idx] = exp

    replay_buffer.idx = (replay_buffer.idx + 1) % RB_TOTAL_EXP

    if replay_buffer.size < RB_TOTAL_EXP:
        replay_buffer.size += 1

def ClearSimulationMap() -> None:
    global SIMULATION_MAP
    SIMULATION_MAP = [[MAP_OBJECT.NULL]*32 for _ in range(32)]

def GenerateObstacles() -> None:
    counter : int = 0
    while counter < OBSTACLE_COUNTER:
        x = rn.randint(1, GRID_LENGTH - 2)
        y = rn.randint(1, GRID_LENGTH - 2)
        if(SIMULATION_MAP[y][x] != MAP_OBJECT.NULL): continue
        SIMULATION_MAP[y][x] = MAP_OBJECT.OBSTACLE
        counter += 1

def InitAgentStartPosition() -> None:
    global AgentStartingPosition

    AgentStartingPosition.y = GRID_LENGTH - 1
    AgentStartingPosition.x = rn.randint(0, GRID_LENGTH - 1)

def InitSimulation() -> None:
    global GoalPos
    InitAgentStartPosition()
    ran_x = rn.randint(0, GRID_LENGTH - 1)
    SIMULATION_MAP[0][ran_x] = MAP_OBJECT.GOAL
    GoalPos.y = 0
    GoalPos.x = ran_x
    GenerateObstacles()

def RestartSimulation() -> None:
    ClearSimulationMap()
    InitSimulation()



#MAIN
MAX_STEPS_PER_GENERATION = 2500
episodes = 1
steps = 0
import matplotlib.pyplot as plt
stored_epsiodes : list[int] = []

def RestartEnvironment() -> None:
    global episodes, steps
    stored_epsiodes.append(steps)
    steps = 0
    episodes += 1
    RestartSimulation()
    UpdateEpsilon()
    UpdateTarget()

    for i in range(AGENT_COUNT):
        agents[i].x = AgentStartingPosition.x
        agents[i].y = AgentStartingPosition.y

def UpdateSimulation() -> None:
    global steps
    steps += 1
    if steps == MAX_STEPS_PER_GENERATION - 1:
        APP_FLAG_ARRAY[APP_FLAGS.SIM_TERMINAL] = True

    UpdateAgents()
    TrainDQN()

def UpdateFlags():
    if APP_FLAG_ARRAY[APP_FLAGS.SIM_TERMINAL]:
        RestartEnvironment()
        if(episodes % 100 == 0): print(f"Epsiode: {episodes}")
        APP_FLAG_ARRAY[APP_FLAGS.SIM_TERMINAL] = False

def Mainloop():
    InitSimulation()
    for _ in range(AGENT_COUNT):
        new_pos = GridCoords()
        new_pos.x = AgentStartingPosition.x
        new_pos.y = AgentStartingPosition.y
        agents.append(new_pos)

    while episodes - 1 < 500:
        UpdateSimulation()
        UpdateFlags()

def PlotResults() -> None:
    plt.plot(stored_epsiodes)

    plt.show()

def Main() -> None:
    InitWeightsEmpty()
    Mainloop()
    PlotResults()

if __name__ == "__main__":
    Main()