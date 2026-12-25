/* Cross-overlay actor handler trampolines for main -> ovl0 references.
 * On N64 these linker symbols resolve to ovl0 RAM addresses (0x800B..0x800D);
 * on PC_PORT each trampoline tail-jumps directly to the compiled host function. */
.text
.globl ovl0_Turret_Handler_ref
ovl0_Turret_Handler_ref: jmp Turret_Handler
.globl ovl0_ProbeDroid_Handler_ref
ovl0_ProbeDroid_Handler_ref: jmp ProbeDroid_Handler
.globl ovl0_Atat_Handler_ref
ovl0_Atat_Handler_ref: jmp Atat_Handler
.globl ovl0_Atst_Handler_ref
ovl0_Atst_Handler_ref: jmp Atst_Handler
.globl ovl0_Shuttle_Handler_ref
ovl0_Shuttle_Handler_ref: jmp Shuttle_Handler
.globl ovl0_Yacht_Handler_ref
ovl0_Yacht_Handler_ref: jmp Yacht_Handler
.globl ovl0_TankDroid_Handler_ref
ovl0_TankDroid_Handler_ref: jmp TankDroid_Handler
.globl ovl0_Wingman_Handler_ref
ovl0_Wingman_Handler_ref: jmp Wingman_Handler
.globl ovl0_TieFighter_Handler_ref
ovl0_TieFighter_Handler_ref: jmp AiMove_SetFlags
.globl ovl0_RadarDish_Handler_ref
ovl0_RadarDish_Handler_ref: jmp RadarDish_Handler
.globl ovl0_Convoy_Handler_ref
ovl0_Convoy_Handler_ref: jmp Convoy_Handler
.globl ovl0_Train_Handler_ref
ovl0_Train_Handler_ref: jmp Train_Handler
.globl ovl0_NonDestructible_Handler_ref
ovl0_NonDestructible_Handler_ref: jmp NonDestructible_Handler_ovl0
.globl ovl0_AttackCraft_Handler_ref
ovl0_AttackCraft_Handler_ref: jmp AttackCraft_Handler
.globl ovl0_Trooper_Handler_ref
ovl0_Trooper_Handler_ref: jmp Trooper_Handler
.globl ovl0_Vehicle_Handler_ref
ovl0_Vehicle_Handler_ref: jmp Vehicle_Handler
.globl ovl0_Atpt_Handler_ref
ovl0_Atpt_Handler_ref: jmp Atpt_Handler
.globl ovl0_Powerup_Handler_ref
ovl0_Powerup_Handler_ref: jmp actor_powerup_handler
.globl ovl0_SoundBox_Handler_ref
ovl0_SoundBox_Handler_ref: jmp SoundBox_Handler
.globl ovl0_ObjGen_Handler_ref
ovl0_ObjGen_Handler_ref: jmp ObjGen_Handler
#if !defined(_WIN32)
.section .note.GNU-stack,"",@progbits
#endif
