#ifndef MOTOR_H
#define MOTOR_H

#define MOTOR_ACCEL_TABLE_SIZE  20
extern uint16_t accel_table[MOTOR_ACCEL_TABLE_SIZE];
#define MOTOR_PERIOD_TABLE_SIZE  20
extern uint16_t period_table[MOTOR_PERIOD_TABLE_SIZE];

enum motor_type
{
    FB_MOTOR = 0,
    ADF_MOTOR,
};

enum motor_state 
{
    MOTOR_STOP = 0,
    MOTOR_ACCEL,
    MOTOR_CONST,
    MOTOR_DECEL
};

struct motor_param
{
    int32_t cursteps;
    uint32_t totalsteps;
    uint32_t conststeps;
    uint16_t curdelsteps;
    uint16_t accelsteps;
    uint16_t decelsteps;
};

struct pwm_param
{
    uint16_t duty;
    uint16_t period;
};

struct stepmotor
{
    struct motor_param motor_config;    //参数配置
    struct pwm_param pwm_config;    //参数配置
    int8_t *name;
    uint8_t state;
    uint8_t type;    
    uint8_t jobmode;
    uint8_t pwmmode;
};

void motor_set_state(uint8_t type, uint8_t state);
uint8_t motor_get_state(uint8_t type);
void motor_step_inc(uint8_t type);
uint16_t motor_get_currentsteps(uint8_t type);
void motor_set_currentsteps(uint8_t type, uint16_t steps);
uint16_t motor_get_accelsteps(uint8_t type);
uint16_t motor_get_decelsteps(uint8_t type);
void motor_set_totalsteps(uint8_t type, uint16_t steps);
uint16_t motor_get_totalsteps(uint8_t type);
uint16_t motor_conststage_last_step(void);
void motor_set_currentdelsteps(uint8_t type, uint16_t steps);
uint16_t motor_get_currentdelsteps(uint8_t type);
void motor_delstep_inc(uint8_t type);
void motor_config(struct stepmotor *pmotor);


#endif
