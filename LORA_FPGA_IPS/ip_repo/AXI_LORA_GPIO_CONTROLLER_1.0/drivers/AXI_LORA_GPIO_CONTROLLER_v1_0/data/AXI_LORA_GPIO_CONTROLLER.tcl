

proc generate {drv_handle} {
	xdefine_include_file $drv_handle "xparameters.h" "AXI_LORA_GPIO_CONTROLLER" \
		"NUM_INSTANCES" "DEVICE_ID" \
		"C_S_AXI_BASEADDR" "C_S_AXI_HIGHADDR" \
		"C_S_AXI_INTR_BASEADDR" "C_S_AXI_INTR_HIGHADDR"
}
