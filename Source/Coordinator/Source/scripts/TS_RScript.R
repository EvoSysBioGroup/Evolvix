#!/usr/bin/Rscript
#THIS IS THE LATEST WORKING VERSION

cat("\nSetting directories and Timestamp..\n")
#set directories and Timestamp
Directory <- paste(commandArgs(TRUE)[1], "Most_Recent", sep="/")
#Directory <- paste("/Users/iratxo/Evolvix/Build/Coordinator/bin/Debug","Results_Most_Recent", sep="/")

PDF_Directory <- paste(Directory, "/", "PDFs", sep="")
TS_Directory  <- paste(Directory, "/", "Raw_Time_Series", sep="")
cat("Gathering the Time Series files..\n")
TS.InputFiles <- list.files(TS_Directory, pattern="\\.txt$", full=TRUE)
NumFile <- length(TS.InputFiles)
vec_Time <- rep(NA, 2*NumFile)
vec_Count <- rep(NA, 2*NumFile)
TS.OutputFiles= rep(NA, NumFile)

#Printing the Plots with independent Axis
for (i in 1:NumFile) {
  Data <- read.table(TS.InputFiles[i], header=TRUE)
  vec_Time[(2*i-1):(2*i)] <- c(min(Data[,1]),max(Data[,1]))
  vec_Count[(2*i-1):(2*i)] <- c(min(Data[,2]),max(Data[,2]))
  Title <- paste("TSC_", names(Data[2]), "_TS_ID-", i-1, sep="")
  TS.OutputFiles[i] = paste(PDF_Directory, "/", Title, ".pdf", sep="")
  pdf(TS.OutputFiles[i], width = 3.75, height = 3.75)
  plot(Data, main=Title, type="o", pch=16, col=i, lwd=2)
  dev.off()
}

Time_lim <- c(min(vec_Time), max(vec_Time))
Count_lim <- c(min(vec_Count), max(vec_Count))

#Printing the Plots to the Overview File

pdf(paste(PDF_Directory, "/", "TSC_Overview", ".pdf", sep=""), width = 3.75, height = 3.75)
for (i in 1:NumFile) {
  Data <- read.table(TS.InputFiles[i], header=TRUE)
 if (i == 1) 
  {plot(Data, main="TimeSeries Overview", xlim=Time_lim, ylab="Parts", ylim=Count_lim, type="o", pch=16, col=i, lwd=2)}
 else 
  {lines(Data, type="o", pch=16, lwd=2, col=i)}
}

for (i in 1:NumFile) {
  Data <- read.table(TS.InputFiles[i], header=TRUE)
  Title <- paste("TSC_", names(Data[2]), "_TS_ID-", i-1, sep="")
  plot(Data, main=Title, xlim=Time_lim, ylim=Count_lim, type="o", pch=16, col=i, lwd=2)

}

dev.off()

cat("DONE\n")