#ifndef PROTO_EXEC_H
#define PROTO_EXEC_H

void *AllocMem(unsigned long size, unsigned long flags);
void FreeMem(void *block, unsigned long size);
void CopyMem(const void *src, void *dst, unsigned long size);
unsigned long SetSignal(unsigned long newsigs, unsigned long mask);

#endif
