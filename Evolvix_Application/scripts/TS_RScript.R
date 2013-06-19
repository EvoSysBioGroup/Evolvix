#!/usr/bin/Rscript
#THIS IS THE LATEST WORKING VERSION
require(reshape2)
require(ggplot2)

print(1)
#set directories and Timestamp
Timestamp <- commandArgs(TRUE)[2]
Directory <- paste(commandArgs(TRUE)[1], "Results_Most_Recent", sep="/")
PDF_Directory <- paste(Directory, "/", "PDFs_", Timestamp, sep="")
TS_Directory  <- paste(Directory, "/", "Raw_Time_Series_", Timestamp, sep="")
print(2)
#gather the Time Series files
TS.Files <- list.files(TS_Directory, 
                       pattern="\\.txt$", full=TRUE)
TS.MData <- melt(lapply( TS.Files, function(x)read.table(x, header= TRUE)), id.vars = "Time")
print(3)
#rename the Columns
names(TS.MData)[names(TS.MData)=="V1"] <- "Time"
names(TS.MData)[names(TS.MData)=="L1"] <- "TS_ID"
names(TS.MData)[names(TS.MData)=="variable"] <- "Part"
names(TS.MData)[names(TS.MData)=="value"] <- "Count"
print(4)
#set the output Filenames
TS.OutputFileNames <- paste(PDF_Directory, "/", "TSC_", 
                            levels(TS.MData$Part), "_ID-", 
                            levels(factor(TS.MData$TS_ID)), "_", ".pdf", sep="") # Part Names
print(5)
#obtain the Time and Count Limits for Fixed Plotting
Time_lim <- c(min(TS.MData$Time), max(TS.MData$Time))
Count_lim <- c(min(TS.MData$Count), max(TS.MData$Count))
print(6)
#set the number of plots in a single page
Plotsperpage <-12
TS.MData$Split <- apply(TS.MData,1, function(row) 1)
j = 1
  for(k in 1:length(TS.MData$TS_ID)) {  
    if(TS.MData$TS_ID[k] <= (Plotsperpage*j)) {
      TS.MData$Split[k] <- j
    } else {
      TS.MData$Split[k] <- j+1
      j <- j+1
    }
  }
print(7)
#plot the Full graph with all the requested Parts
TS.Full <- ggplot(TS.MData, aes(Time, Count)) + 
  geom_line(aes(colour = Part)) + 
  theme_bw() +
  scale_x_continuous("Time", limits= Time_lim) + 
  scale_y_continuous("Count", limits= Count_lim) +
  theme(legend.position = "none") +
  labs(title = paste("Timeseries Overview", "    ", Timestamp))

#open PDF file
pdf(file = paste(PDF_Directory, "/", "TSC_Overview", "_", ".pdf", sep=""))
print(TS.Full)
print(8)
#plot a grid of graphs in multiple pages (Currently at 3colx4row or Plotsperpage <-12 )
for(i in unique(TS.MData$Split)) {
  TS.PlotData <- subset(TS.MData, TS.MData$Split==i)
  TS.PlotOverview <- ggplot(TS.PlotData, aes(Time, Count)) + 
  geom_line(aes(colour = Part)) + 
  theme_bw() +
  theme(aspect.ratio = .6) +
  facet_wrap(~ Part, ncol=3, nrow=(Plotsperpage/3)) +
  scale_x_continuous("Time", limits= Time_lim) + 
  scale_y_continuous("Count", limits= Count_lim) +
  theme(legend.position = "none") +
  labs(title = paste("Timeseries Overview", "    ", Timestamp))
print(TS.PlotOverview)
}
print(9)
#Plot the Single Graphs with fixed and unfixed axis, in the Overview pdf for the former and in separate files for the latter
for(i in 1:length(TS.OutputFileNames)) {
  TS.SingleData <- subset(TS.MData, TS.MData$TS_ID==i)
  
  TS.SinglePlot <- ggplot(TS.SingleData, aes(Time, Count)) + 
    geom_line() + 
    theme_bw() +
    scale_x_continuous("Time", limits= Time_lim) + 
    scale_y_continuous("Count", limits= Count_lim) +
    theme(legend.position = "none") +
    labs(title = paste(as.character(TS.SingleData$Part[1]), "    ", Timestamp))
  
  print(TS.SinglePlot)
  
  TS.SinglePlot <- ggplot(TS.SingleData, aes(Time, Count)) + 
    geom_line() + 
    theme_bw() +
    scale_x_continuous("Time") + 
    scale_y_continuous("Count") +
    theme(legend.position = "none") +
    labs(title = paste(as.character(TS.SingleData$Part[1]), "    ", Timestamp))
  
  suppressMessages(ggsave(TS.OutputFileNames[i], TS.SinglePlot))
}
print(10)
dev.off()



