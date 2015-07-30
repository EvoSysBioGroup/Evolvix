TS_Directory  <- "/Users/iratxo/Evolvix-working/Build/Evolvix/Workers/Debug"
TS.InputFiles <- list.files(TS_Directory, pattern="^TS_MyFirstQuery_.*\\.txt$", full=TRUE)
NumFile <- length(TS.InputFiles)

vec_Count <- rep(NA, 2*NumFile)

for (i in 1:NumFile) {
  Data <- read.table(TS.InputFiles[i], header=TRUE)
  vec_Count[(2*i-1):(2*i)] <- c(min(Data[,2]),max(Data[,2]))
}
Count_lim <- c(min(vec_Count, na.rm=TRUE), max(vec_Count, na.rm=TRUE))

Data <- read.table(TS.InputFiles[1], header=TRUE)

par(mar=c(5.1, 4.1, 4.1, 8.1), xpd=TRUE)
plot(Data, type="o", ylim=Count_lim, ylab="Lynx", main="MyFirstQuery", pch = 1, cex = .5)

legend('topright', # places a legend at the appropriate place 
       c("Lynx","der(Lynx)", "der(der(Lynx))"), # puts text in the legend
       lty=c(1,1), # gives the legend appropriate symbols (lines)
       inset=c(-0.1,-0.1),
       lwd=c(2.5,2.5),col=c("blue","red","green"))

for (i in 2:NumFile) {
  Data <- read.table(TS.InputFiles[i], header=TRUE)
  par(new = TRUE)
  plot(Data, type = "o", axes = FALSE, bty = "n", xlab = "", ylab = "", col=i, ylim=Count_lim, pch = 1, cex = .5)
}



TS_2nd_Directory  <- "/Users/iratxo/Evolvix-working/Build/Evolvix/Workers/Debug/TS_Sync_MySecondQuery.txt"
Data <- read.table(TS_2nd_Directory, header=TRUE)
NumFile <- ncol(Data)
vec_Count <- rep(NA, 2*NumFile)

for (i in 2:NumFile) {
  vec_Count[(2*i-1):(2*i)] <- c(min(Data[,i]),max(Data[,i]))
}
Count_lim <- c(min(vec_Count, na.rm=TRUE), max(vec_Count, na.rm=TRUE))


par(mar=c(5.1, 4.1, 4.1, 8.1), xpd=TRUE)

plot(Data[,1], Data[,2], type="o", ylab="Prey", xlab="Time", ylim=Count_lim, main="MySecondQuery", col=1, pch = 1, cex = .5)
legend('topright', # places a legend at the appropriate place 
       c("Prey","der(Prey)"), # puts text in the legend
       lty=c(1,1), # gives the legend appropriate symbols (lines)
       lwd=c(2.5,2.5),col=c(1,2))

for(i : 2:NumFile){
  par(new = TRUE)
  plot(Data[,1], Data[,i], type = "o", axes = FALSE, bty = "n", ylim=Count_lim, xlab = "", ylab = "", col=i-1, pch = 1, cex = .5)
}