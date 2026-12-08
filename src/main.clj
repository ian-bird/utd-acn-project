(ns main)

(def ^:dynamic *this-node-num* nil)

(def ^:dynamic *stop-time* nil)

(defmacro with-node-num
  [n & body]
  "start a dynamic scope with *this-node-num* set to the provided value"
  `(binding [*this-node-num* ~n] ~@body))

(defn now!
  []
  "get the current system time in millis since unix epoch"
  (.getTime (new java.util.Date)))

(defmacro repeat-for-ms
  [duration rest & body]
  "start a dynamic scope with *stop-time* set to the appropriate point in the future.
   Additionally, run the body repeatedly, resting for the appropriate amount of time
   between repetitions."
  `(binding [*stop-time* (+ (now!) ~duration)]
     (loop []
       (let [result# (do ~@body)]
         (if (< (now!) *stop-time*)
           (do (Thread/sleep ~rest) (recur))
           result#)))))


(defn read-input!
  []
  "read the input from the file.
   !!!uses *this-node-num* dynamic variable!!!"
  (let [fname (format "./input_%d" *this-node-num*)]
    (try (slurp fname) (catch Exception _ (do (spit fname "") "")))))

(defn basic-send!
  [what]
  "send something to the output.
   !!!uses *this-node-num* dynamic variable!!!"
  (spit (format "./output_%d" *this-node-num*) (print-str what)))

