data.path <- "episodes.txt"

data <- read.table(data.path)
n <- nrow(data)

pdf("docs/images/results.pdf")

plot(
    data$V1,
    type = "l",
    xlab = "Episodes",
    ylab = "Steps",
    ylim = c(0, max(data$V1) + 100),
    main = "Results of training."
)


abline(h = data$V1[n], col = "red", lty = 2, lwd = 2)

legend(
    "topright",
    legend = paste("Steps at episode", n, ":", data$V1[n]),
    col = "red",
    lty = 2,
    lwd = 2
)

dev.off()