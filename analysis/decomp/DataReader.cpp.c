// #### module: DataReader.cpp   (2 functions) ####

// ===== sub_3CEB0  DataReader_Create  size=79 =====

undefined8 * DataReader_Create(void)

{
  undefined **ppuVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0xfffffffffffffffe;
  ppuVar1 = DataReader_GetAllocator(0);
  puVar2 = (undefined8 *)(**(code **)*ppuVar1)(ppuVar1,8,L"src\\DataReader.cpp",0x2b,uVar3);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    puVar2 = DataReader_ManagerCtor(puVar2);
  }
  return puVar2;
}



// ===== sub_3CF00  DataReader_Destroy  size=75 =====

void DataReader_Destroy(undefined8 *param_1)

{
  undefined8 *puVar1;
  undefined **ppuVar2;
  
  puVar1 = (undefined8 *)*param_1;
  FUN_7ff6ce73cf80(puVar1);
  ppuVar2 = DataReader_GetAllocator(0);
  (**(code **)(*ppuVar2 + 0x10))(ppuVar2,puVar1,L"src\\DataReader.cpp",0x32);
  *param_1 = 0;
  return;
}


