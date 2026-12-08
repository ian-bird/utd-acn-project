(ns coordinator)

(require '[clojure.string :as str])
(require '[clojure.java.io :as io])

(def +num-nodes+ 10)

(def ^:dynamic *topology* nil)

(defmacro with-topology
  [fname & body]
  `(binding [*topology* ~(->> (str/split (slurp fname) #"\n")
                              (map (comp read-string (partial format "(%s)")))
                              (reduce (fn [h [l-val r-val]]
                                        (if (h l-val)
                                          (update h l-val (partial conj r-val))
                                          (assoc h l-val (hash-set r-val))))
                                {}))]
     ~@body))

(defn file-maint!
  []
  "performs all the coordination tasks of moving data to the right
   input/output files based off the topology
   !!!must be run within dynamic scope of *topology*!!!"
  (let [t *topology*]
    (run! (fn [x]
            (let [message (slurp (format "./output_%d" x))]
              (spit (format "./output_%d" x) "")
              (run! #(spit (format "./input_%d" %) message :append true)
                    (get t x #{}))))
          (range +num-nodes+))))

(defn file-init!
  []
  "set all the files up to their initial, empty states."
  (run! (fn [x]
          (spit (format "./output_%d" x) "")
          (spit (format "./input_%d" x) ""))
        (range +num-nodes+)))
